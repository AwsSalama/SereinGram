// Generated from proto/serein/settings/v1/ghost.proto by tools/serein/codegen; do not edit.
#include "serein/hooks/gen/ghost.h"

#include "serein/core/options.h"
#include "serein/schema/gen/settings/ghost.h"

namespace Serein::Hooks::Ghost {

bool GhostMode(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(Serein::Ghost::kGhostMode);
}

rpl::producer<bool> GhostModeValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(Serein::Ghost::kGhostMode);
}

bool GhostAllAccounts() {
	return ForDevice().Get(Serein::Ghost::kGhostAllAccounts);
}

rpl::producer<bool> GhostAllAccountsValue() {
	return ForDevice().Value(Serein::Ghost::kGhostAllAccounts);
}

bool GhostHideReadReceipts(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(Serein::Ghost::kGhostHideReadReceipts);
}

rpl::producer<bool> GhostHideReadReceiptsValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(Serein::Ghost::kGhostHideReadReceipts);
}

bool GhostHideStoryViews(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(Serein::Ghost::kGhostHideStoryViews);
}

rpl::producer<bool> GhostHideStoryViewsValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(Serein::Ghost::kGhostHideStoryViews);
}

bool GhostHideOnline(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(Serein::Ghost::kGhostHideOnline);
}

rpl::producer<bool> GhostHideOnlineValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(Serein::Ghost::kGhostHideOnline);
}

bool GhostHideTyping(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(Serein::Ghost::kGhostHideTyping);
}

rpl::producer<bool> GhostHideTypingValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(Serein::Ghost::kGhostHideTyping);
}

bool GhostHideViewIncrements(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(Serein::Ghost::kGhostHideViewIncrements);
}

rpl::producer<bool> GhostHideViewIncrementsValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(Serein::Ghost::kGhostHideViewIncrements);
}

bool GhostReadOnInteract(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(Serein::Ghost::kGhostReadOnInteract);
}

rpl::producer<bool> GhostReadOnInteractValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(Serein::Ghost::kGhostReadOnInteract);
}

bool GhostMarkReadAfterSending(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(Serein::Ghost::kGhostMarkReadAfterSending);
}

rpl::producer<bool> GhostMarkReadAfterSendingValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(Serein::Ghost::kGhostMarkReadAfterSending);
}

bool GhostReadOnInteractReaction(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(Serein::Ghost::kGhostReadOnInteractReaction);
}

rpl::producer<bool> GhostReadOnInteractReactionValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(Serein::Ghost::kGhostReadOnInteractReaction);
}

bool GhostReadOnInteractPoll(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(Serein::Ghost::kGhostReadOnInteractPoll);
}

rpl::producer<bool> GhostReadOnInteractPollValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(Serein::Ghost::kGhostReadOnInteractPoll);
}

bool GhostExplicitReadReceipts(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(Serein::Ghost::kGhostExplicitReadReceipts);
}

rpl::producer<bool> GhostExplicitReadReceiptsValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(Serein::Ghost::kGhostExplicitReadReceipts);
}

QString ReadReceiptExceptions(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(Serein::Ghost::kReadReceiptExceptions);
}

rpl::producer<QString> ReadReceiptExceptionsValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(Serein::Ghost::kReadReceiptExceptions);
}

bool GhostSendSilently(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(Serein::Ghost::kGhostSendSilently);
}

rpl::producer<bool> GhostSendSilentlyValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(Serein::Ghost::kGhostSendSilently);
}

bool GhostUseScheduledMessages(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Get(Serein::Ghost::kGhostUseScheduledMessages);
}

rpl::producer<bool> GhostUseScheduledMessagesValue(gsl::not_null<Main::Session*> session) {
	return ForAccount(session).Value(Serein::Ghost::kGhostUseScheduledMessages);
}

} // namespace Serein::Hooks::Ghost
