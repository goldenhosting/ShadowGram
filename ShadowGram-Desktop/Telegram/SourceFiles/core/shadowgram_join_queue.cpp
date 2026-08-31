#include "core/shadowgram_join_queue.h"

#include "main/main_session.h"
#include "apiwrap.h"
#include "api/api_chat_invite.h" // For some invite constants if needed
#include <QRegularExpression>

namespace ShadowGram {

JoinQueueManager &JoinQueueManager::Instance() {
	static JoinQueueManager instance;
	return instance;
}

JoinQueueManager::JoinQueueManager() : _timer([this] { processNext(); }) {
}

void JoinQueueManager::enqueue(not_null<Main::Session*> session, const QString &hash) {
	_queue.push({ session, hash });
	if (!_processing) {
		processNext();
	}
}

void JoinQueueManager::processNext() {
	if (_queue.empty()) {
		_processing = false;
		return;
	}

	_processing = true;
	auto req = _queue.front();
	_queue.pop();

	req.session->api().request(MTPmessages_ImportChatInvite(
		MTP_string(req.hash)
	)).done([=](const MTPmessages_ChatInviteJoinResult &result) {
		// Just handle the updates if needed, or simply do nothing since it joined.
		// A full implementation would parse result, but this is a background queue.
		_timer.callOnce(5000);
	}).fail([=](const MTP::Error &error) {
		const auto &errType = error.type();
		int delayMs = 5000;
		if (errType.startsWith(qstr("FLOOD_WAIT_"))) {
			auto seconds = errType.mid(11).toInt();
			if (seconds <= 0) seconds = 60; // fallback
			delayMs = (seconds + 2) * 1000; // wait flood wait + 2s
			// Re-enqueue because it failed due to flood wait
			_queue.push(req);
		} else {
			// Other error, just proceed to next in 5s
		}
		_timer.callOnce(delayMs);
	}).send();
}

} // namespace ShadowGram
