#include "boxes/shadowscan_box.h"

#include "ui/vertical_list.h"
#include "ui/widgets/labels.h"
#include "ui/widgets/buttons.h"
#include "ui/wrap/vertical_layout.h"
#include "styles/style_layers.h"
#include "styles/style_boxes.h"
#include "styles/style_settings.h"

void ShadowScanBox(
    not_null<Ui::GenericBox*> box,
    const ShadowGram::Scan::ScanResult &scanResult,
    const QString &aiAnalysis) {
    
    box->setTitle(rpl::single(u"ShadowScan Result"_q));

    auto container = box->verticalLayout();

    // Hashes
    container->add(object_ptr<Ui::FlatLabel>(
        container,
        "MD5: " + scanResult.md5,
        st::boxLabel));
    
    container->add(object_ptr<Ui::FlatLabel>(
        container,
        "SHA-256: " + scanResult.sha256,
        st::boxLabel));

    if (scanResult.fileType == "apk" && !scanResult.foundPermissions.isEmpty()) {
        Ui::AddSkip(container);
        container->add(object_ptr<Ui::FlatLabel>(
            container,
            "Permissions detected:",
            st::boxLabel));
        
        QString perms;
        int max_show = 10;
        int showed = 0;
        for (const auto &p : scanResult.foundPermissions) {
            perms += "- " + p + "\n";
            if (++showed >= max_show) {
                perms += "... and " + QString::number(scanResult.foundPermissions.size() - max_show) + " more";
                break;
            }
        }
        
        container->add(object_ptr<Ui::FlatLabel>(
            container,
            perms,
            st::boxLabel));
    } else if (scanResult.fileType == "exe") {
        Ui::AddSkip(container);
        container->add(object_ptr<Ui::FlatLabel>(
            container,
            "PE Format: " + QString(scanResult.isPeExecutable ? "Valid" : "Invalid") + 
            "\nSections: " + QString::number(scanResult.peSectionsCount),
            st::boxLabel));
    }

    Ui::AddSkip(container);
    container->add(object_ptr<Ui::FlatLabel>(
        container,
        "AI Analysis:",
        st::boxLabel));
    
    auto aiLabel = object_ptr<Ui::FlatLabel>(container, aiAnalysis, st::boxLabel);
    aiLabel->setSelectable(true);
    container->add(std::move(aiLabel));

    box->addButton(rpl::single(u"Close"_q), [=] {
        box->closeBox();
    });
}
