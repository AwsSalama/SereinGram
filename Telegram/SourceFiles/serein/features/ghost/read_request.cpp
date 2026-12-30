#include "serein/features/ghost/read_request.h"

#include "apiwrap.h"
#include "data/data_channel.h"
#include "data/data_histories.h"
#include "data/data_msg_id.h"
#include "data/data_peer.h"
#include "data/data_session.h"
#include "history/history.h"
#include "history/history_item.h"
#include "main/main_session.h"

namespace Serein::Ghost {

void SendReadRequest(
		gsl::not_null<History*> history,
		MsgId tillId) {
	if (!IsServerMsgId(tillId)) {
		return;
	}
	const auto session = &history->session();
	const auto finished = [] {
	};
	if (const auto channel = history->peer->asChannel()) {
		session->api().request(MTPchannels_ReadHistory(
			channel->inputChannel(),
			MTP_int(tillId)
		)).done(finished).fail(finished).send();
	} else {
		session->api().request(MTPmessages_ReadHistory(
			history->peer->input(),
			MTP_int(tillId)
		)).done([=](const MTPmessages_AffectedMessages &result) {
			session->api().applyAffectedMessages(history->peer, result);
		}).fail(finished).send();
	}
}

void ReadInboxDirectly(gsl::not_null<History*> history) {
	if (history->lastServerMessageKnown()) {
		const auto last = history->lastServerMessage();
		SendReadRequest(history, last ? last->id : MsgId());
		return;
	} else if (history->loadedAtBottom()) {
		if (const auto lastId = history->maxMsgId()) {
			SendReadRequest(history, lastId);
			return;
		} else if (history->loadedAtTop()) {
			return;
		}
	}
	history->owner().histories().requestDialogEntry(history, [=] {
		const auto last = history->lastServerMessage();
		SendReadRequest(history, last ? last->id : MsgId());
	});
}

} // namespace Serein::Ghost
