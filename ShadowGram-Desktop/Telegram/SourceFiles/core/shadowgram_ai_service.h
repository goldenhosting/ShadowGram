#pragma once

#include <QtCore/QString>
#include <QtNetwork/QNetworkAccessManager>
#include <QtNetwork/QNetworkReply>
#include <functional>
#include <memory>

namespace ShadowGram {
namespace Ai {

class Service : public QObject {
	Q_OBJECT
public:
	static Service &Instance();

	void generateReply(
		const QString &incomingMessage,
		std::function<void(QString)> onSuccess,
		std::function<void(QString)> onError = nullptr);

	void sendPrompt(
		const QString &prompt,
		std::function<void(QString)> onSuccess,
		std::function<void(QString)> onError = nullptr) {
		generateReply(prompt, std::move(onSuccess), std::move(onError));
	}

private:
	Service();
	~Service() = default;

	std::unique_ptr<QNetworkAccessManager> _networkManager;
};

} // namespace Ai
} // namespace ShadowGram
