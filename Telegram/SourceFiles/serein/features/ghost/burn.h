#pragma once

#include <gsl/pointers>

class HistoryItem;
struct FullMsgId;

namespace Main {
class Session;
} // namespace Main

namespace Ui {
class PopupMenu;
} // namespace Ui

namespace Window {
class SessionController;
} // namespace Window

namespace Serein::Ghost {

void MarkBurned(
	gsl::not_null<Main::Session*> session,
	FullMsgId itemId);
[[nodiscard]] bool IsBurned(gsl::not_null<const HistoryItem*> item);

void InsertBurnAction(
	Ui::PopupMenu *menu,
	HistoryItem *item,
	Window::SessionController *controller);

} // namespace Serein::Ghost
