#pragma once

#include "serein/schema/gen/settings/ghost.h"

namespace Serein::Ghost {

enum class Activity {
	ReadReceipt,
	StoryView,
	Online,
	Typing,
	ViewIncrement,
};

enum class Interaction {
	Send,
	Reaction,
	Poll,
};

struct Policy {
	bool enabled = false;
	bool hideReadReceipts = true;
	bool hideStoryViews = true;
	bool hideOnline = true;
	bool hideTyping = true;
	bool hideViewIncrements = false;
	bool readOnInteract = true;
	bool markReadAfterSending = true;
	bool readOnInteractReaction = true;
	bool readOnInteractPoll = true;
	bool useScheduledMessages = false;
	bool sendSilently = false;
};

[[nodiscard]] Policy Read(Options &account, Options &device);
[[nodiscard]] bool Enabled(Options &account, Options &device);
[[nodiscard]] bool SetEnabled(Options &account, Options &device, bool enabled);
[[nodiscard]] bool Allows(const Policy &policy, Activity activity);
[[nodiscard]] bool OfflineAfterSending(const Policy &policy);
[[nodiscard]] bool ReadOnInteract(
	const Policy &policy,
	Interaction interaction);
[[nodiscard]] bool MarkReadAfterSending(const Policy &policy);
[[nodiscard]] bool ScheduleOutgoing(const Policy &policy);
[[nodiscard]] bool SendSilently(const Policy &policy);

} // namespace Serein::Ghost
