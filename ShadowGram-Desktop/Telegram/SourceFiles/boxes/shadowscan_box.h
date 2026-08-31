#pragma once

#include "ui/layers/generic_box.h"
#include "core/shadowscan_engine.h"

void ShadowScanBox(
    not_null<Ui::GenericBox*> box,
    const ShadowGram::Scan::ScanResult &scanResult,
    const QString &aiAnalysis);
