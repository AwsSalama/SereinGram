#pragma once

#include "base/basic_types.h"

#include <gsl/pointers>
#include <vector>

class HistoryItem;

namespace tl {
template <typename bare>
class boxed;
} // namespace tl

class MTPupdates;
using MTPUpdates = tl::boxed<MTPupdates>;

namespace MTP {
class Error;
} // namespace MTP
namespace Api {
struct SendAction;
} // namespace Api
namespace Data {
enum class ForwardOptions;
} // namespace Data

namespace Serein::Hooks {

[[nodiscard]] bool NeedsRestrictedForward(
	const std::vector<gsl::not_null<HistoryItem*>> &items);
void SendRestrictedForward(
	const Api::SendAction &action,
	gsl::not_null<HistoryItem*> item,
	Data::ForwardOptions options,
	Fn<void(const MTPUpdates&)> done,
	Fn<void(const MTP::Error&)> fail);

} // namespace Serein::Hooks
