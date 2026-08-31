#pragma once

#include <QtCore/QObject>
#include <QtCore/QTimer>
#include <QtCore/QString>
#include <vector>
#include "data/data_document.h"
#include "data/data_file_origin.h"

namespace ShadowGram {

class DownloadScheduler : public QObject {
	Q_OBJECT

public:
	static DownloadScheduler &Instance();

	void setNightModeEnabled(bool enabled);
	bool isNightModeEnabled() const;
	bool isTimeAllowed() const;

	void queueDownload(DocumentData *document, Data::FileOrigin origin, const QString &finalPath, LoadFromCloudSetting fromCloud);

private:
	DownloadScheduler();
	~DownloadScheduler() = default;

	void checkSchedule();

	struct QueuedDownload {
		DocumentData *document;
		Data::FileOrigin origin;
		QString finalPath;
		LoadFromCloudSetting fromCloud;
	};

	bool _nightModeEnabled = false;
	QTimer _timer;
	std::vector<QueuedDownload> _queue;
};

} // namespace ShadowGram
