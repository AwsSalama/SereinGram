#include "serein/hooks/ghost.h"

#include "serein/features/ghost/model/policy.h"
#include "serein/features/ghost/read_request.h"
#include "apiwrap.h"
#include "base/call_delayed.h"
#include "data/data_histories.h"
#include "data/data_session.h"
#include "history/history.h"
#include "main/main_session.h"

namespace Serein::Hooks {
namespace {

constexpr auto kOfflineAfterSendingDelay = crl::time(1000);

void ReadAfterInteraction(
		gsl::not_null<History*> history,
		Ghost::Interaction interaction) {
	if (AllowReadReceiptIn(history)) {
		return;
	}
	const auto session = &history->session();
	const auto policy = Ghost::Read(ForAccount(session), ForDevice());
	if (!Ghost::ReadOnInteract(policy, interaction)) {
		return;
	}
	session->data().histories().readInbox(history);
	Ghost::ReadInboxDirectly(history);
}

} // namespace

void OnSendingMessage(gsl::not_null<History*> history) {
	ReadAfterInteraction(history, Ghost::Interaction::Send);
	const auto session = &history->session();
	const auto policy = Ghost::Read(ForAccount(session), ForDevice());
	if (Ghost::OfflineAfterSending(policy)) {
		base::call_delayed(kOfflineAfterSendingDelay, session, [=] {
			session->api().request(MTPaccount_UpdateStatus(
				MTP_bool(true)
			)).send();
		});
	}
}

void OnReaction(gsl::not_null<History*> history) {
	ReadAfterInteraction(history, Ghost::Interaction::Reaction);
}

void OnPollVote(gsl::not_null<History*> history) {
	ReadAfterInteraction(history, Ghost::Interaction::Poll);
}

} // namespace Serein::Hooks
