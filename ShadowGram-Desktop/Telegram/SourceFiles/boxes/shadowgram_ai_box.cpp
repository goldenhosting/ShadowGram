#include "boxes/shadowgram_ai_box.h"

#include "lang/lang_keys.h"
#include "ui/vertical_list.h"
#include "ui/widgets/buttons.h"
#include "ui/widgets/fields/input_field.h"
#include "ui/widgets/checkbox.h"
#include "ui/widgets/labels.h"
#include "ui/wrap/vertical_layout.h"
#include "ui/layers/box_content.h"
#include "styles/style_layers.h"
#include "styles/style_boxes.h"
#include "styles/style_settings.h"
#include "core/application.h"
#include "core/file_utilities.h"
#include "core/shadowgram_download_scheduler.h"

#include <QtCore/QSettings>
#include <QtCore/QDir>
#include <QtCore/QFile>

void ShadowGramAiBox(not_null<Ui::GenericBox*> box) {
	box->setTitle(rpl::single(u"ShadowGram AI & Assistant"_q));

	auto container = box->verticalLayout();

	// Read existing settings
	QSettings settings("ShadowGram", "Client");
	const auto aiUrl = settings.value("AiApiUrl", "https://api.groq.com/openai/v1/chat/completions").toString();
	const auto aiKey = settings.value("AiApiKey", "").toString();
	const auto aiModel = settings.value("AiModel", "llama3-8b-8192").toString();
	const auto aiPrompt = settings.value("AiSystemPrompt", "You are a helpful assistant.").toString();
	const auto autoReplyEnabled = settings.value("AiAutoReplyEnabled", false).toBool();
	const auto summarizeEnabled = settings.value("AiSummarizeEnabled", false).toBool();
	const auto blacklistedChannels = settings.value("BlacklistedChannels", "").toString();
	const auto spamWords = settings.value("SpamWords", "").toString();
	// Add UI elements
	Ui::AddSkip(container);
	
	container->add(object_ptr<Ui::FlatLabel>(
		container,
		u"API Provider URL:"_q,
		st::boxLabel));
	const auto urlField = container->add(object_ptr<Ui::InputField>(
		container,
		st::defaultInputField,
		rpl::single(u"API URL"_q),
		aiUrl));
	
	Ui::AddSkip(container);
	
	container->add(object_ptr<Ui::FlatLabel>(
		container,
		u"API Key:"_q,
		st::boxLabel));
	const auto keyField = container->add(object_ptr<Ui::InputField>(
		container,
		st::defaultInputField,
		rpl::single(u"Your secret API Key"_q),
		aiKey));
	
	Ui::AddSkip(container);

	container->add(object_ptr<Ui::FlatLabel>(
		container,
		u"Model Name:"_q,
		st::boxLabel));
	const auto modelField = container->add(object_ptr<Ui::InputField>(
		container,
		st::defaultInputField,
		rpl::single(u"Model (e.g. gpt-4o, llama3)"_q),
		aiModel));

	Ui::AddSkip(container);

	container->add(object_ptr<Ui::FlatLabel>(
		container,
		u"System Prompt:"_q,
		st::boxLabel));
	const auto promptField = container->add(object_ptr<Ui::InputField>(
		container,
		st::defaultInputField,
		rpl::single(u"Instructions for the AI"_q),
		aiPrompt));
	promptField->setMaxLength(4096);

	Ui::AddSkip(container);

	const auto autoReplyCheck = container->add(object_ptr<Ui::Checkbox>(
		container,
		u"Enable AI Auto-Reply (Private Chats)"_q,
		autoReplyEnabled,
		st::defaultCheckbox));

	Ui::AddSkip(container);

	const auto summarizeCheck = container->add(object_ptr<Ui::Checkbox>(
		container,
		u"Enable Daily Unread Summarizer"_q,
		summarizeEnabled,
		st::defaultCheckbox));

	Ui::AddSkip(container);

	container->add(object_ptr<Ui::FlatLabel>(
		container,
		u"Blacklisted Channels (comma-separated usernames or IDs):"_q,
		st::boxLabel));
	const auto blacklistField = container->add(object_ptr<Ui::InputField>(
		container,
		st::defaultInputField,
		rpl::single(u"e.g. spam_channel, 123456789"_q),
		blacklistedChannels));
	
	Ui::AddSkip(container);

	container->add(object_ptr<Ui::FlatLabel>(
		container,
		u"Spam Filter Words (comma-separated):"_q,
		st::boxLabel));
	const auto spamField = container->add(object_ptr<Ui::InputField>(
		container,
		st::defaultInputField,
		rpl::single(u"e.g. casino, crypto, click here"_q),
		spamWords));

	Ui::AddSkip(container);

	const auto exportBtn = container->add(object_ptr<Ui::RoundButton>(
		container,
		rpl::single(u"Export Local Media Cache"_q),
		st::defaultBoxButton));
	
	exportBtn->setClickedCallback([=] {
		FileDialog::GetFolder(box->getDelegate()->outerContainer(), u"Select Folder to Export Media"_q, QString(), [=](const QString &folder) {
			if (folder.isEmpty()) return;
			// A simple logic to copy files from common cache directory
			QDir cacheDir(cWorkingDir() + "tdata/user_data/cache");
			if (cacheDir.exists()) {
				int count = 0;
				for (const auto &info : cacheDir.entryInfoList(QDir::Files)) {
					if (info.size() > 1024 * 10) { // > 10kb
						QString ext = info.fileName().endsWith(".tg") ? "" : ".jpg"; // basic assumption
						QFile::copy(info.absoluteFilePath(), folder + "/" + info.fileName() + ext);
						count++;
					}
				}
				box->getDelegate()->show(Box([=](not_null<Ui::GenericBox*> b) {
					b->setTitle(rpl::single(u"Export Complete"_q));
					b->addRow(object_ptr<Ui::FlatLabel>(b, "Successfully exported " + QString::number(count) + " files.", st::boxLabel));
					b->addButton(rpl::single(u"OK"_q), [b] { b->closeBox(); });
				}));
			}
		});
	});

	Ui::AddSkip(container);

	const auto nightModeEnabled = settings.value("NightDownloadMode", false).toBool();
	const auto nightModeCheck = container->add(object_ptr<Ui::Checkbox>(
		container,
		u"Enable Night Download Scheduler (01:00 - 07:00)"_q,
		nightModeEnabled,
		st::defaultCheckbox));

	box->addButton(tr::lng_settings_save(), [=] {
		QSettings settings("ShadowGram", "Client");
		settings.setValue("AiApiUrl", urlField->getLastText());
		settings.setValue("AiApiKey", keyField->getLastText());
		settings.setValue("AiModel", modelField->getLastText());
		settings.setValue("AiSystemPrompt", promptField->getLastText());
		settings.setValue("AiAutoReplyEnabled", autoReplyCheck->checked());
		settings.setValue("AiSummarizeEnabled", summarizeCheck->checked());
		settings.setValue("BlacklistedChannels", blacklistField->getLastText());
		settings.setValue("SpamWords", spamField->getLastText());
		settings.setValue("NightDownloadMode", nightModeCheck->checked());

		ShadowGram::DownloadScheduler::Instance().setNightModeEnabled(nightModeCheck->checked());

		box->closeBox();
	});

	box->addButton(tr::lng_cancel(), [=] {
		box->closeBox();
	});
}
