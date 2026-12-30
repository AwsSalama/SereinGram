#include "serein/features/ghost/burn.h"

#include "serein/hooks/ghost.h"
#include "serein/hooks/menu/actions.h"
#include "apiwrap.h"
#include "data/data_channel.h"
#include "data/data_media_types.h"
#include "data/data_peer.h"
#include "data/data_session.h"
#include "history/history.h"
#include "history/history_item.h"
#include "lang/lang_keys.h"
#include "main/main_session.h"
#include "ui/widgets/menu/menu.h"
#include "ui/widgets/menu/menu_action.h"
#include "ui/widgets/popup_menu.h"
#include "window/window_session_controller.h"
#include "styles/style_serein.h"

#include <map>
#include <set>

namespace Serein::Ghost {
namespace {

[[nodiscard]] std::map<Main::Session*, std::set<FullMsgId>> &Burned() {
	static auto result = std::map<Main::Session*, std::set<FullMsgId>>();
	return result;
}

} // namespace

void MarkBurned(
		gsl::not_null<Main::Session*> session,
		FullMsgId itemId) {
	const auto [i, fresh] = Burned().try_emplace(session);
	if (fresh) {
		session->lifetime().add([=] { Burned().erase(session); });
	}
	i->second.emplace(itemId);
}

bool IsBurned(gsl::not_null<const HistoryItem*> item) {
	const auto &marks = Burned();
	const auto i = marks.find(&item->history()->session());
	return (i != marks.end()) && i->second.contains(item->fullId());
}

void InsertBurnAction(
		Ui::PopupMenu *menu,
		HistoryItem *item,
		Window::SessionController *controller) {
	if (!menu || !item || !controller || !item->isRegular() || item->out()) {
		return;
	}
	const auto media = item->media();
	if (!media || media->ttlSeconds() <= 0) {
		return;
	}
	if (Hooks::AllowReadReceiptIn(item->history()) || Hooks::IsBurned(item)) {
		return;
	}
	const auto session = &controller->session();
	const auto itemId = item->fullId();
	const auto failed = [] {
	};
	auto widget = base::make_unique_q<Ui::Menu::Action>(
		menu->menu(),
		menu->menu()->st(),
		tr::lng_serein_menu_burn(tr::now),
		crl::guard(controller, [=] {
			const auto current = session->data().message(itemId);
			if (!current || !current->isRegular()) {
				return;
			}
			const auto history = current->history();
			const auto ids = MTP_vector<MTPint>(1, MTP_int(current->id));
			const auto finished = [=] {
				MarkBurned(session, itemId);
				if (const auto updated = session->data().message(itemId)) {
					updated->markContentsRead();
					session->data().requestItemViewRefresh(updated);
				}
			};
			if (const auto channel = history->peer->asChannel()) {
				session->api().request(MTPchannels_ReadMessageContents(
					channel->inputChannel(),
					ids
				)).done([=](const MTPBool &) {
					finished();
				}).fail(failed).send();
			} else {
				session->api().request(MTPmessages_ReadMessageContents(
					ids
				)).done([=](const MTPmessages_AffectedMessages &result) {
					session->api().applyAffectedMessages(history->peer, result);
					finished();
				}).fail(failed).send();
			}
		}),
		&st::sereinMenuIconBurn,
		&st::sereinMenuIconBurn);
	Menu::Tag(
		menu->insertAction(Menu::DeleteActionIndex(menu), std::move(widget)),
		Menu::ActionId::Burn);
}

} // namespace Serein::Ghost

namespace Serein::Hooks {

bool IsBurned(gsl::not_null<const HistoryItem*> item) {
	return Serein::Ghost::IsBurned(item);
}

} // namespace Serein::Hooks
