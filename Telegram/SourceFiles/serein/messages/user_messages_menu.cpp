#include "serein/messages/user_messages_menu.h"

#include "data/data_forum_topic.h"
#include "data/data_peer.h"
#include "data/data_session.h"
#include "dialogs/dialogs_key.h"
#include "history/history.h"
#include "history/history_item.h"
#include "lang/lang_keys.h"
#include "main/main_session.h"
#include "ui/widgets/popup_menu.h"
#include "window/window_session_controller.h"
#include "styles/style_menu_icons.h"

namespace Serein::Messages {

void InsertUserMessagesAction(
		Ui::PopupMenu *menu,
		HistoryItem *item,
		Window::SessionController *controller) {
	if (!menu || !item || !controller || !item->isHistoryEntry()) {
		return;
	}
	const auto peer = item->history()->peer;
	if (!peer->isChat() && !peer->isMegagroup()) {
		return;
	}
	const auto id = item->fullId();
	menu->addAction(
		tr::lng_serein_user_messages(tr::now),
		crl::guard(controller, [=] {
			const auto session = &controller->session();
			const auto current = session->data().message(id);
			if (!current) {
				return;
			}
			const auto history = current->history();
			const auto peer = history->peer;
			const auto topic = current->topic();
			const auto key = (topic && !peer->isUser())
				? Dialogs::Key{ topic }
				: Dialogs::Key{ history };
			controller->searchInChat(key, current->from());
		}),
		&st::menuIconTTL);
}

} // namespace Serein::Messages
