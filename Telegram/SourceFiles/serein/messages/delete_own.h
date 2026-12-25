#pragma once

#include <gsl/pointers>

class PeerData;

namespace Window {
class SessionController;
} // namespace Window

namespace Serein::Messages {

[[nodiscard]] bool CanDeleteOwn(gsl::not_null<PeerData*> peer);
void ShowDeleteOwn(
	gsl::not_null<Window::SessionController*> controller,
	gsl::not_null<PeerData*> peer);

} // namespace Serein::Messages
