#pragma once

#include <gsl/pointers>

class History;
struct MsgId;

namespace Serein::Ghost {

void SendReadRequest(gsl::not_null<History*> history, MsgId tillId);
void ReadInboxDirectly(gsl::not_null<History*> history);

} // namespace Serein::Ghost
