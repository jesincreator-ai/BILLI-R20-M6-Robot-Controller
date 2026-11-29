#include "billi/manager/manager.hpp"
#include <cstdint>

int main() {
  using namespace billi::protocol;
  billi::controller::Manager manager;
  if (manager.id() != ManagerId::Controller) return 1;
  manager.tick(42U);
  if (manager.last_tick_ms() != 42U) return 2;

  Message request{}, response{};
  request.header.source = ManagerId::Chief;
  request.header.destination = manager.id();
  request.header.type = MessageType::Request;
  request.header.message_id = 17U;
  request.header.correlation_id = 9U;
  if (manager.handle(request, response) != Status::Rejected) return 3;
  if (response.header.source != manager.id()) return 4;
  if (response.header.destination != request.header.source) return 5;
  if (response.header.type != MessageType::Response) return 6;
  if (response.header.message_id != request.header.message_id) return 7;

  Message bad = request;
  bad.header.destination = ManagerId::Guardian;
  response = {};
  response.header.message_id = 99U;
  if (manager.handle(bad, response) != Status::Invalid) return 8;
  if (response.header.message_id != 99U) return 9;

  bad = request;
  bad.header.major = static_cast<std::uint16_t>(kProtocolMajor + 1U);
  if (manager.handle(bad, response) != Status::Invalid) return 10;
  bad = request;
  bad.header.payload_size = static_cast<std::uint16_t>(kMaxPayloadBytes + 1U);
  if (manager.handle(bad, response) != Status::Invalid) return 11;
  bad = request;
  bad.header.timeout_ms = 0U;
  if (manager.handle(bad, response) != Status::Invalid) return 12;

  bad = request;
  bad.header.priority = Priority::Emergency;
  if (manager.handle(bad, response) != Status::Rejected) return 13;

  if (manager.capability() == nullptr || manager.capability()[0] == '\\0') return 14;
  return 0;
}
