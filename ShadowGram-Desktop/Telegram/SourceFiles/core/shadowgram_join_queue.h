#pragma once

#include <QtCore/QString>
#include <queue>
#include "base/timer.h"
#include "base/basic_types.h"

namespace Main {
class Session;
} // namespace Main

namespace ShadowGram {

class JoinQueueManager {
public:
	static JoinQueueManager &Instance();
	
	void enqueue(not_null<Main::Session*> session, const QString &hash);
	
private:
	JoinQueueManager();
	void processNext();

	struct Request {
		not_null<Main::Session*> session;
		QString hash;
	};
	std::queue<Request> _queue;
	base::Timer _timer;
	bool _processing = false;
};

} // namespace ShadowGram
