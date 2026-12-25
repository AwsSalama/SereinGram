#include "serein/messages/delete_own.h"

#include "apiwrap.h"
#include "base/call_delayed.h"
#include "base/random.h"
#include "data/data_channel.h"
#include "data/data_chat.h"
#include "data/data_peer.h"
#include "data/data_search_controller.h"
#include "data/data_session.h"
#include "data/data_user.h"
#include "history/history.h"
#include "history/history_item.h"
#include "lang/lang_keys.h"
#include "main/main_session.h"
#include "mtproto/mtproto_response.h"
#include "ui/boxes/confirm_box.h"
#include "window/window_session_controller.h"
#include "styles/style_layers.h"

#include <algorithm>

namespace Serein::Messages {
namespace {

constexpr auto kPerPage = 100;

[[nodiscard]] crl::time BatchDelay() {
	return crl::time(500 + base::RandomValue<int>() % 500);
}

void DeleteOwnMessages(gsl::not_null<PeerData*> peer) {
	const auto session = &peer->session();
	if (const auto channel = peer->asChannel()) {
		if (channel->isMegagroup() && channel->canDeleteMessages()) {
			session->api().deleteAllFromParticipant(channel, session->user());
			return;
		}
	}

	const auto collected = std::make_shared<std::vector<MsgId>>();
	const auto removeNext = std::make_shared<Fn<void(int)>>();
	const auto requestNext = std::make_shared<Fn<void(MsgId)>>();
	const auto finish = [=] {
		crl::on_main([=] {
			*removeNext = nullptr;
			*requestNext = nullptr;
		});
	};

	*removeNext = [=](int index) {
		if (index >= int(collected->size())) {
			finish();
			return;
		}
		const auto count = std::min<int>(
			kPerPage,
			int(collected->size()) - index);
		auto ids = QVector<MTPint>();
		ids.reserve(count);
		for (auto i = 0; i != count; ++i) {
			ids.push_back(MTP_int((*collected)[index + i].bare));
		}
		const auto done = [=](const MTPmessages_AffectedMessages &result) {
			session->api().applyAffectedMessages(peer, result);
			const auto history = session->data().history(peer);
			auto remove = std::vector<not_null<HistoryItem*>>();
			for (const auto &id : ids) {
				history->rememberDeletedMessage(MsgId(id.v));
				if (const auto item = session->data().message(
						peer,
						MsgId(id.v))) {
					remove.push_back(item);
				}
			}
			if (!remove.empty()) {
				session->data().notifyItemsAboutToBeDestroyed(remove);
				for (const auto &item : remove) {
					item->destroy();
				}
				history->requestChatListMessage();
			}
			const auto deleted = index + int(ids.size());
			base::call_delayed(BatchDelay(), session, [=] {
				(*removeNext)(deleted);
			});
		};
		const auto fail = [=](const MTP::Error &error) {
			const auto type = error.type();
			if (type.startsWith(u"FLOOD_WAIT_"_q)
				|| type.startsWith(u"FLOOD_PREMIUM_WAIT_"_q)) {
				const auto underscore = type.lastIndexOf('_');
				const auto seconds = (underscore >= 0)
					? type.mid(underscore + 1).toInt()
					: 0;
				const auto delay = crl::time(std::max(seconds, 1) * 1000);
				base::call_delayed(delay, session, [=] {
					(*removeNext)(index);
				});
				return;
			}
			if (type == u"MESSAGE_DELETE_FORBIDDEN"_q
				|| type == u"MSG_ID_INVALID"_q
				|| type == u"MESSAGE_ID_INVALID"_q) {
				base::call_delayed(BatchDelay(), session, [=] {
					(*removeNext)(index + int(ids.size()));
				});
				return;
			}
			finish();
		};
		if (const auto channel = peer->asChannel()) {
			session->api().request(MTPchannels_DeleteMessages(
				channel->inputChannel(),
				MTP_vector<MTPint>(ids)
			)).done(done).fail(fail).handleFloodErrors().send();
		} else {
			using Flag = MTPmessages_DeleteMessages::Flag;
			session->api().request(MTPmessages_DeleteMessages(
				MTP_flags(Flag::f_revoke),
				MTP_vector<MTPint>(ids)
			)).done(done).fail(fail).handleFloodErrors().send();
		}
	};

	*requestNext = [=](MsgId from) {
		using Flag = MTPmessages_Search::Flag;
		auto request = MTPmessages_Search(
			MTP_flags(Flag::f_from_id),
			peer->input(),
			MTP_string(),
			MTP_inputPeerSelf(),
			MTP_inputPeerEmpty(), // saved_peer_id
			MTPVector<MTPReaction>(), // saved_reaction
			MTP_int(0), // top_msg_id
			MTP_inputMessagesFilterEmpty(),
			MTP_int(0), // min_date
			MTP_int(0), // max_date
			MTP_int(from.bare),
			MTP_int(0), // add_offset
			MTP_int(kPerPage),
			MTP_int(0), // max_id
			MTP_int(0), // min_id
			MTP_long(0)); // hash
		session->api().request(
			std::move(request)
		).done([=](const Api::HistoryRequestResult &result) {
			auto parsed = Api::ParseHistoryResult(
				peer,
				from,
				Data::LoadDirection::Before,
				result);
			auto minId = MsgId();
			for (const auto &id : parsed.messageIds) {
				if (!minId || id < minId) {
					minId = id;
				}
				collected->push_back(id);
			}
			if (int(parsed.messageIds.size()) == kPerPage && minId) {
				(*requestNext)(minId - MsgId(1));
			} else {
				(*removeNext)(0);
			}
		}).fail([=](const MTP::Error &) {
			finish();
		}).send();
	};

	(*requestNext)(MsgId(0));
}

} // namespace

bool CanDeleteOwn(gsl::not_null<PeerData*> peer) {
	if (const auto chat = peer->asChat()) {
		return chat->amIn();
	} else if (const auto channel = peer->asChannel()) {
		return channel->isMegagroup() && channel->amIn();
	}
	return false;
}

void ShowDeleteOwn(
		gsl::not_null<Window::SessionController*> controller,
		gsl::not_null<PeerData*> peer) {
	if (controller->showFrozenError()) {
		return;
	}
	controller->show(Ui::MakeConfirmBox({
		.text = tr::lng_serein_delete_own_confirmation(tr::now),
		.confirmed = [=](Fn<void()> &&close) {
			DeleteOwnMessages(peer);
			close();
		},
		.confirmText = tr::lng_box_delete(),
		.cancelText = tr::lng_cancel(),
		.confirmStyle = &st::attentionBoxButton,
	}));
}

} // namespace Serein::Messages
