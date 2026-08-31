#include "core/shadowgram_ai_service.h"

#include <QtCore/QSettings>
#include <QtCore/QJsonDocument>
#include <QtCore/QJsonObject>
#include <QtCore/QJsonArray>
#include <QtNetwork/QNetworkRequest>
#include <QtNetwork/QNetworkReply>

namespace ShadowGram {
namespace Ai {

Service &Service::Instance() {
	static Service instance;
	return instance;
}

Service::Service()
: _networkManager(std::make_unique<QNetworkAccessManager>(this)) {
}

void Service::generateReply(
		const QString &incomingMessage,
		std::function<void(QString)> onSuccess,
		std::function<void(QString)> onError) {
	
	QSettings settings("ShadowGram", "Client");
	const auto aiUrl = settings.value("AiApiUrl", "").toString();
	const auto aiKey = settings.value("AiApiKey", "").toString();
	const auto aiModel = settings.value("AiModel", "llama3-8b-8192").toString();
	const auto aiPrompt = settings.value("AiSystemPrompt", "You are a helpful assistant.").toString();
	
	if (aiUrl.isEmpty() || aiKey.isEmpty()) {
		if (onError) onError("AI API URL or Key is empty.");
		return;
	}

	QNetworkRequest request((QUrl(aiUrl)));
	request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

	bool isGemini = aiUrl.contains("generativelanguage.googleapis.com");
	QJsonObject payload;

	if (isGemini) {
		// Gemini format
		request.setRawHeader("x-goog-api-key", aiKey.toUtf8());
		
		QJsonObject systemPart;
		systemPart["text"] = aiPrompt;
		QJsonArray systemParts;
		systemParts.append(systemPart);
		QJsonObject systemInstruction;
		systemInstruction["parts"] = systemParts;
		
		QJsonObject userPart;
		userPart["text"] = incomingMessage;
		QJsonArray userParts;
		userParts.append(userPart);
		QJsonObject userContent;
		userContent["parts"] = userParts;
		QJsonArray contents;
		contents.append(userContent);
		
		QJsonObject generationConfig;
		generationConfig["temperature"] = 0.2;
		generationConfig["maxOutputTokens"] = 180;
		payload["generationConfig"] = generationConfig;
		
		payload["system_instruction"] = systemInstruction;
		payload["contents"] = contents;
	} else {
		// OpenAI / Groq format
		request.setRawHeader("Authorization", ("Bearer " + aiKey).toUtf8());

		QJsonObject systemMessage;
		systemMessage["role"] = "system";
		systemMessage["content"] = aiPrompt;

		QJsonObject userMessage;
		userMessage["role"] = "user";
		userMessage["content"] = incomingMessage;

		QJsonArray messagesArray;
		messagesArray.append(systemMessage);
		messagesArray.append(userMessage);

		payload["model"] = aiModel;
		payload["messages"] = messagesArray;
		payload["temperature"] = 0.2;
		payload["max_tokens"] = 180;
	}

	QJsonDocument doc(payload);
	QByteArray postData = doc.toJson();

	QNetworkReply *reply = _networkManager->post(request, postData);
	connect(reply, &QNetworkReply::finished, this, [=]() {
		reply->deleteLater();
		
		int statusCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
		
		if (reply->error() != QNetworkReply::NoError) {
			if (onError) {
				QString errorMsg = QString("Network Error: %1 (HTTP %2)").arg(reply->errorString()).arg(statusCode);
				if (statusCode == 429) {
					errorMsg = "API Rate Limit Exceeded (HTTP 429). Please try again later.";
				} else if (statusCode == 401) {
					errorMsg = "API Key is invalid or unauthorized (HTTP 401).";
				} else if (reply->error() == QNetworkReply::OperationCanceledError || reply->error() == QNetworkReply::TimeoutError) {
					errorMsg = "Request timed out or was canceled.";
				}
				onError(errorMsg);
			}
			return;
		}

		QByteArray responseBytes = reply->readAll();
		QJsonParseError parseError;
		QJsonDocument responseDoc = QJsonDocument::fromJson(responseBytes, &parseError);
		
		if (parseError.error != QJsonParseError::NoError) {
			if (onError) onError(QString("Invalid JSON response from AI: %1").arg(parseError.errorString()));
			return;
		}
		
		try {
			if (responseDoc.isObject()) {
				QJsonObject root = responseDoc.object();
				
				if (isGemini) {
					if (root.contains("candidates") && root["candidates"].isArray()) {
						QJsonArray candidates = root["candidates"].toArray();
						if (!candidates.isEmpty()) {
							QJsonObject firstCandidate = candidates[0].toObject();
							if (firstCandidate.contains("content") && firstCandidate["content"].isObject()) {
								QJsonObject content = firstCandidate["content"].toObject();
								if (content.contains("parts") && content["parts"].isArray()) {
									QJsonArray parts = content["parts"].toArray();
									if (!parts.isEmpty()) {
										QJsonObject part = parts[0].toObject();
										if (onSuccess) onSuccess(part["text"].toString());
										return;
									}
								}
							}
						}
					}
				} else {
					if (root.contains("choices") && root["choices"].isArray()) {
						QJsonArray choices = root["choices"].toArray();
						if (!choices.isEmpty()) {
							QJsonObject firstChoice = choices[0].toObject();
							if (firstChoice.contains("message") && firstChoice["message"].isObject()) {
								QJsonObject messageObj = firstChoice["message"].toObject();
								if (messageObj.contains("content")) {
									QString content = messageObj["content"].toString();
									if (onSuccess) onSuccess(content);
									return;
								}
							}
						}
					}
				}
			}
			if (onError) onError("Failed to parse AI response structure.");
		} catch (const std::exception &e) {
			if (onError) onError(QString("Exception during AI response parsing: %1").arg(e.what()));
		} catch (...) {
			if (onError) onError("Unknown exception during AI response parsing.");
		}
	});
}

} // namespace Ai
} // namespace ShadowGram
