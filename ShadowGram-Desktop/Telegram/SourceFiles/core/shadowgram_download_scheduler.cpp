#include "core/shadowgram_download_scheduler.h"
#include <QtCore/QTime>
#include "core/application.h"
#include "window/window_controller.h"

namespace ShadowGram {

DownloadScheduler &DownloadScheduler::Instance() {
	static DownloadScheduler instance;
	return instance;
}

DownloadScheduler::DownloadScheduler() {
	connect(&_timer, &QTimer::timeout, this, &DownloadScheduler::checkSchedule);
	_timer.start(60 * 1000); // Check every minute
}

void DownloadScheduler::setNightModeEnabled(bool enabled) {
	_nightModeEnabled = enabled;
	if (enabled) {
		checkSchedule();
	}
}

bool DownloadScheduler::isNightModeEnabled() const {
	return _nightModeEnabled;
}

bool DownloadScheduler::isTimeAllowed() const {
	// Let's say Night Mode is between 01:00 and 07:00
	QTime now = QTime::currentTime();
	return now.hour() >= 1 && now.hour() < 7;
}

void DownloadScheduler::queueDownload(DocumentData *document, Data::FileOrigin origin, const QString &finalPath, LoadFromCloudSetting fromCloud) {
	_queue.push_back({document, origin, finalPath, fromCloud});
}

void DownloadScheduler::checkSchedule() {
	if (!_nightModeEnabled) {
		return;
	}

	if (isTimeAllowed() && !_queue.empty()) {
		for (const auto &item : _queue) {
			// Trigger download
			item.document->save(item.origin, item.finalPath, item.fromCloud, true);
		}
		_queue.clear();
		if (const auto window = Core::App().activeWindow()) {
			window->showToast("Night Downloads Started.");
		}
	}
}

} // namespace ShadowGram
