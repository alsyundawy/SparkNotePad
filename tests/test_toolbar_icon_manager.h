#pragma once
/*
 * This file is part of SparkNotePad.
 * Copyright 2026 Harry DS Alsyundawy (SparkNotePad Maintainer)
 *
 * SparkNotePad is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */

#include <cmath>
#ifdef isinf
#undef isinf
#endif
#ifdef isnan
#undef isnan
#endif

#include <QCoreApplication>
#include <QObject>
#include <QTest>
#include <QMenu>
#include <QMenuBar>
#include <QToolBar>
#include <QAction>
#include <QString>
#include <QStringList>
#include "features/ToolbarIconManager.h"

class TestToolbarIconManager : public QObject {
    Q_OBJECT

private slots:
    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testBuiltInPacksExist() const {
        const auto *manager = ToolbarIconManager::instance();
        const QList<ToolbarIconPack> packs = manager->availablePacks();

        // 69 built-in packs (39 base + 30 modern packs from downloads)
        QCOMPARE(packs.size(), 69);

        const QStringList expectedPackIds = {
            QString::fromLatin1("modernRibbon"),
            QString::fromLatin1("fugue"),
            QString::fromLatin1("aero_win7"),
            QString::fromLatin1("windows7"),
            QString::fromLatin1("fluent_regular"),
            QString::fromLatin1("fluent_filled"),
            QString::fromLatin1("windows11"),
            QString::fromLatin1("notepadPlusPlus"),
            QString::fromLatin1("glossy_orange"),
            QString::fromLatin1("windowsXp"),
            QString::fromLatin1("notepadNext"),
            QString::fromLatin1("vibrantDuotone"),
            QString::fromLatin1("monochrome"),
            QString::fromLatin1("eleganticons"),
            QString::fromLatin1("seven"),
            QString::fromLatin1("mignon"),
            QString::fromLatin1("palette"),
            QString::fromLatin1("diagonal"),
            QString::fromLatin1("aksara-arch-linux"),
            QString::fromLatin1("aksara-elementary-os"),
            QString::fromLatin1("aksara-icon-pack-rounded"),
            QString::fromLatin1("aksara-macos-bigsur"),
            QString::fromLatin1("aksara-npp-vista"),
            QString::fromLatin1("aksara-npp-win10"),
            QString::fromLatin1("aksara-npp-win11"),
            QString::fromLatin1("aksara-npp-xp"),
            QString::fromLatin1("aksara-ubuntu-yaru"),
            QString::fromLatin1("aksara-vista-aero"),
            QString::fromLatin1("pastel"),
            QString::fromLatin1("notepad_pro"),
            QString::fromLatin1("royal_blue"),
            QString::fromLatin1("fluent_modern"),
            QString::fromLatin1("macos_bigsur_modern"),
            QString::fromLatin1("dark_neon_pro"),
            QString::fromLatin1("macos_glass"),
            QString::fromLatin1("modern_flat_colorful"),
            QString::fromLatin1("glossy_3d_skeuomorphic"),
            QString::fromLatin1("retro_8bit_pixel"),
            QString::fromLatin1("sketchy_doodle"),
            // 30 modern icon packs
            QString::fromLatin1("01-macos-big-sur"),
            QString::fromLatin1("02-windows-11-fluent"),
            QString::fromLatin1("03-fluent-glass"),
            QString::fromLatin1("04-dark-neon-pro"),
            QString::fromLatin1("05-modern-colorful"),
            QString::fromLatin1("06-metallic-pro"),
            QString::fromLatin1("07-material-design-3"),
            QString::fromLatin1("08-neumorphism"),
            QString::fromLatin1("09-claymorphism"),
            QString::fromLatin1("10-aurora-gradient"),
            QString::fromLatin1("11-bento-grid"),
            QString::fromLatin1("12-cyber-y2k"),
            QString::fromLatin1("13-glassmorphism-light"),
            QString::fromLatin1("14-windows-xp"),
            QString::fromLatin1("15-flat-20-squircle"),
            QString::fromLatin1("16-techno-blueprint"),
            QString::fromLatin1("17-pastel-dream"),
            QString::fromLatin1("18-vaporwave"),
            QString::fromLatin1("19-neo-brutalism"),
            QString::fromLatin1("20-monochrome-steel"),
            QString::fromLatin1("21-deep-space"),
            QString::fromLatin1("22-liquid-glass"),
            QString::fromLatin1("23-retro-mac-os-classic"),
            QString::fromLatin1("24-holographic"),
            QString::fromLatin1("25-earthy-organic"),
            QString::fromLatin1("26-ai-generative"),
            QString::fromLatin1("27-high-tech-carbon"),
            QString::fromLatin1("28-synthwave-neon"),
            QString::fromLatin1("29-fluent-acrylic"),
            QString::fromLatin1("30-swiss-minimal-3d"),
        };

        for (const QString &id : expectedPackIds) {
            const ToolbarIconPack *pack = manager->findPackById(id);
            QVERIFY2(pack != nullptr,
                     qPrintable(QString::fromLatin1("Pack ") + id + QString::fromLatin1(" should exist")));
            QVERIFY(!pack->displayName.isEmpty());
            QVERIFY(!pack->basePath.isEmpty());
            QVERIFY(pack->isBuiltIn);
        }

        // Verify legacy and Aksara aliases resolve smoothly
        QVERIFY(manager->findPackById(QString::fromLatin1("fluentUi")) != nullptr);
        QVERIFY(manager->findPackById(QString::fromLatin1("windows11")) != nullptr);
        QVERIFY(manager->findPackById(QString::fromLatin1("windows7")) != nullptr);
        QVERIFY(manager->findPackById(QString::fromLatin1("seven_icons")) != nullptr);
        QVERIFY(manager->findPackById(QString::fromLatin1("notepadPlusPlus")) != nullptr);
        QVERIFY(manager->findPackById(QString::fromLatin1("filledFluentUi")) != nullptr);
        QVERIFY(manager->findPackById(QString::fromLatin1("aksara_npp_win11")) != nullptr);
        QVERIFY(manager->findPackById(QString::fromLatin1("notepadPro")) != nullptr);
        QVERIFY(manager->findPackById(QString::fromLatin1("royalBlue")) != nullptr);
        QVERIFY(manager->findPackById(QString::fromLatin1("fluentModern")) != nullptr);
        QVERIFY(manager->findPackById(QString::fromLatin1("darkNeonPro")) != nullptr);
        QVERIFY(manager->findPackById(QString::fromLatin1("macosGlass")) != nullptr);
        QVERIFY(manager->findPackById(QString::fromLatin1("modernFlatColorful")) != nullptr);
        QVERIFY(manager->findPackById(QString::fromLatin1("glossy3dSkeuomorphic")) != nullptr);
        QVERIFY(manager->findPackById(QString::fromLatin1("retro8bitPixel")) != nullptr);
        QVERIFY(manager->findPackById(QString::fromLatin1("sketchyDoodle")) != nullptr);
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testCanonicalActionNameMapping() const {
        QCOMPARE(ToolbarIconManager::canonicalNameForAction("actionNew"), QString("newfile"));
        QCOMPARE(ToolbarIconManager::canonicalNameForAction("actionOpen"), QString("openFile"));
        QCOMPARE(ToolbarIconManager::canonicalNameForAction("actionSave"), QString("saved"));
        QCOMPARE(ToolbarIconManager::canonicalNameForAction("actionSaveAll"), QString("saveAll"));
        QCOMPARE(ToolbarIconManager::canonicalNameForAction("actionClose"), QString("closeFile"));
        QCOMPARE(ToolbarIconManager::canonicalNameForAction("actionCloseAll"), QString("closeAll"));
        QCOMPARE(ToolbarIconManager::canonicalNameForAction("actionPrint"), QString("printer"));
        QCOMPARE(ToolbarIconManager::canonicalNameForAction("actionWordWrap"), QString("wrap"));
        QCOMPARE(ToolbarIconManager::canonicalNameForAction("actionShowAllCharacters"), QString("invisibleChar"));
        QCOMPARE(ToolbarIconManager::canonicalNameForAction("actionPreferences"), QString("settings"));
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testIconSizeSwitching() const {
        auto *manager = ToolbarIconManager::instance();

        manager->setIconSize(QSize(16, 16));
        QCOMPARE(manager->currentIconSize(), QSize(16, 16));

        manager->setIconSize(QSize(20, 20));
        QCOMPARE(manager->currentIconSize(), QSize(20, 20));

        manager->setIconSize(QSize(24, 24));
        QCOMPARE(manager->currentIconSize(), QSize(24, 24));

        manager->setIconSize(QSize(32, 32));
        QCOMPARE(manager->currentIconSize(), QSize(32, 32));

        manager->setIconSize(QSize(48, 48));
        QCOMPARE(manager->currentIconSize(), QSize(48, 48));

        manager->setIconSize(QSize(64, 64));
        QCOMPARE(manager->currentIconSize(), QSize(64, 64));

        // Restore default
        manager->setIconSize(QSize(24, 24));
        QCOMPARE(manager->currentIconSize(), QSize(24, 24));
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testIconResolutionAcrossPacks() const {
        const auto *manager = ToolbarIconManager::instance();

        const QStringList testActions = {
            QString::fromLatin1("actionNew"),
            QString::fromLatin1("actionOpen"),
            QString::fromLatin1("actionSave"),
            QString::fromLatin1("actionCut"),
            QString::fromLatin1("actionCopy"),
            QString::fromLatin1("actionPaste"),
            QString::fromLatin1("actionPasteAndMatchStyle"),
            QString::fromLatin1("actionUndo"),
            QString::fromLatin1("actionRedo"),
            QString::fromLatin1("actionRestart"),
            QString::fromLatin1("actionPreferences"),
            QString::fromLatin1("actionExit"),
            QString::fromLatin1("actionSelectAll"),
            QString::fromLatin1("actionIncreaseIndent"),
            QString::fromLatin1("actionDecreaseIndent"),
            QString::fromLatin1("actionSearchGoogle"),
        };

        const QStringList packs = {
            QString::fromLatin1("modernRibbon"),
            QString::fromLatin1("fugue"),
            QString::fromLatin1("aero_win7"),
            QString::fromLatin1("windows7"),
            QString::fromLatin1("fluent_regular"),
            QString::fromLatin1("fluent_filled"),
            QString::fromLatin1("glossy_orange"),
            QString::fromLatin1("windowsXp"),
            QString::fromLatin1("notepadNext"),
            QString::fromLatin1("vibrantDuotone"),
            QString::fromLatin1("monochrome"),
            QString::fromLatin1("windows11"),
            QString::fromLatin1("fluentUi"),
            QString::fromLatin1("eleganticons"),
            QString::fromLatin1("seven"),
            QString::fromLatin1("mignon"),
            QString::fromLatin1("palette"),
            QString::fromLatin1("diagonal"),
            QString::fromLatin1("pastel"),
            QString::fromLatin1("notepad_pro"),
            QString::fromLatin1("royal_blue"),
            QString::fromLatin1("fluent_modern"),
            QString::fromLatin1("macos_bigsur_modern"),
            QString::fromLatin1("dark_neon_pro"),
            QString::fromLatin1("macos_glass"),
            QString::fromLatin1("modern_flat_colorful"),
            QString::fromLatin1("glossy_3d_skeuomorphic"),
            QString::fromLatin1("retro_8bit_pixel"),
            QString::fromLatin1("sketchy_doodle"),
            QString::fromLatin1("01-macos-big-sur"),
            QString::fromLatin1("02-windows-11-fluent"),
            QString::fromLatin1("03-fluent-glass"),
            QString::fromLatin1("04-dark-neon-pro"),
            QString::fromLatin1("14-windows-xp"),
            QString::fromLatin1("30-swiss-minimal-3d"),
        };

        for (const QString &packId : packs) {
            for (const QString &act : testActions) {
                const QIcon icon = manager->getActionIcon(act, packId);
                QVERIFY2(!icon.isNull(),
                         qPrintable(QString::fromLatin1("Icon for ") + act + QString::fromLatin1(" in pack ") + packId +
                                    QString::fromLatin1(" should resolve")));
            }
        }
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testApplyToToolbar() const {
        auto *manager = ToolbarIconManager::instance();
        QToolBar toolBar;

        auto *actNew = new QAction(QString::fromLatin1("New"), &toolBar);
        actNew->setObjectName(QString::fromLatin1("actionNew"));
        toolBar.addAction(actNew);

        auto *actSave = new QAction(QString::fromLatin1("Save"), &toolBar);
        actSave->setObjectName(QString::fromLatin1("actionSave"));
        toolBar.addAction(actSave);

        manager->setPack(QString::fromLatin1("fluentUi"), &toolBar);
        QVERIFY(!actNew->icon().isNull());
        QVERIFY(!actSave->icon().isNull());

        manager->setPack(QString::fromLatin1("windowsXp"), &toolBar);
        QVERIFY(!actNew->icon().isNull());
        QVERIFY(!actSave->icon().isNull());

        manager->setPack(QString::fromLatin1("windows7"), &toolBar);
        QVERIFY(!actNew->icon().isNull());
        QVERIFY(!actSave->icon().isNull());

        manager->setPack(QString::fromLatin1("modernRibbon"), &toolBar);
        QVERIFY(!actNew->icon().isNull());
        QVERIFY(!actSave->icon().isNull());
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testApplyToWindow() const {
        auto *manager = ToolbarIconManager::instance();
        QWidget window;
        auto *actCut = new QAction(QString::fromLatin1("Cut"), &window);
        actCut->setObjectName(QString::fromLatin1("actionCut"));
        auto *actCopy = new QAction(QString::fromLatin1("Copy"), &window);
        actCopy->setObjectName(QString::fromLatin1("actionCopy"));

        manager->setPack(QString::fromLatin1("windowsXp"));
        manager->applyToWindow(&window);
        QVERIFY(!actCut->icon().isNull());
        QVERIFY(!actCopy->icon().isNull());
        QVERIFY(actCut->isIconVisibleInMenu());

        manager->setPack(QString::fromLatin1("windows7"));
        manager->applyToWindow(&window);
        QVERIFY(!actCut->icon().isNull());
        QVERIFY(!actCopy->icon().isNull());
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testNewWindowActionUsesPackIconNotLegacyBadge() const {
        const auto *manager = ToolbarIconManager::instance();
        QVERIFY(manager->canonicalNameForAction(QStringLiteral("actionNewWindow")) == QStringLiteral("newfile"));
        const QIcon newWinIcon = manager->getActionIcon(QStringLiteral("actionNewWindow"), QStringLiteral("fluentUi"));
        const QIcon newIcon = manager->getActionIcon(QStringLiteral("actionNew"), QStringLiteral("fluentUi"));
        QVERIFY(!newWinIcon.isNull());
        QCOMPARE(newWinIcon.pixmap(QSize(16, 16)).toImage(), newIcon.pixmap(QSize(16, 16)).toImage());
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testApplyToMenuAlignsMixedColumnsAndPreservesPureTextMenus() const {
        auto *manager = ToolbarIconManager::instance();
        manager->setPack(QStringLiteral("modernRibbon"));

        // 1. Mixed menu (icon action + iconless action + checkable + submenu):
        //    Every visible action should have uniform 16x16 (@1x and @2x) icons on macOS menubar,
        //    and non-checkable plain items + submenus should receive transparent spacers on all platforms.
        QMenuBar bar;
        QMenu *mixedMenu = bar.addMenu(QStringLiteral("Mixed"));

        auto *actNew = new QAction(QStringLiteral("New"), mixedMenu);
        actNew->setObjectName(QStringLiteral("actionNew"));
        mixedMenu->addAction(actNew);

        auto *actPlain = new QAction(QStringLiteral("Plain Item"), mixedMenu);
        mixedMenu->addAction(actPlain);

        auto *actCheckable = new QAction(QStringLiteral("Checkable Item"), mixedMenu);
        actCheckable->setCheckable(true);
        actCheckable->setChecked(true);
        mixedMenu->addAction(actCheckable);

        auto *subMenu = mixedMenu->addMenu(QStringLiteral("Submenu"));
        auto *subActA = new QAction(QStringLiteral("Alpha"), subMenu);
        auto *subActB = new QAction(QStringLiteral("Beta"), subMenu);
        subMenu->addAction(subActA);
        subMenu->addAction(subActB);

        mixedMenu->addSeparator();

        // Pure oversized custom icon (e.g. 64x64) should be normalized to exact 16x16 logical extent
        QPixmap bigPm(64, 64);
        bigPm.fill(Qt::darkCyan);
        auto *actBig = new QAction(QIcon(bigPm), QStringLiteral("Big Custom"), mixedMenu);
        mixedMenu->addAction(actBig);

        manager->applyToMenu(mixedMenu);

        QVERIFY(!actNew->icon().isNull());
        QVERIFY(!actNew->property("sparkSpacerIcon").toBool());
        QVERIFY(actNew->isIconVisibleInMenu());

        QVERIFY(!actPlain->icon().isNull());
        QVERIFY(actPlain->property("sparkSpacerIcon").toBool());
        QVERIFY(actPlain->isIconVisibleInMenu());

        QVERIFY(!subMenu->menuAction()->icon().isNull());
        QVERIFY(subMenu->menuAction()->property("sparkSpacerIcon").toBool());
        QVERIFY(subMenu->menuAction()->isIconVisibleInMenu());

#ifdef Q_OS_MACOS
        if (!QCoreApplication::testAttribute(Qt::AA_DontUseNativeMenuBar)) {
            QVERIFY(!actCheckable->icon().isNull());
            QVERIFY(actCheckable->property("sparkSpacerIcon").toBool());
        }
#endif

        // Big custom icon normalized cleanly to 16x16 (@1x and @2x) while original saved intact
        QVERIFY(!actBig->icon().isNull());
        QVERIFY(!actBig->property("sparkSpacerIcon").toBool());
        QVERIFY(actBig->icon().availableSizes().contains(QSize(16, 16)));
        const QPixmap p1x = actBig->icon().pixmap(QSize(16, 16), 1.0);
        const QPixmap p2x = actBig->icon().pixmap(QSize(16, 16), 2.0);
        QCOMPARE(p1x.size(), QSize(16, 16));
        QCOMPARE(p2x.size(), QSize(32, 32));

        // Switching packs must preserve Big Custom's real icon (not clobber sparkDefaultIcon with spacer)
        manager->setPack(QString::fromLatin1("fluentUi"));
        manager->applyToMenu(mixedMenu);
        QVERIFY(!actBig->icon().isNull());
        QVERIFY(!actBig->property("sparkSpacerIcon").toBool());
        QVERIFY(actPlain->property("sparkSpacerIcon").toBool());

        // 2. Pure-text submenu inside mixed menu must NOT receive spurious spacers
        QVERIFY(subActA->icon().isNull());
        QVERIFY(!subActA->property("sparkSpacerIcon").toBool());
        QVERIFY(subActB->icon().isNull());
        QVERIFY(!subActB->property("sparkSpacerIcon").toBool());

        // 3. Standalone pure-text menu must NOT receive spacers
        QMenu pureTextMenu;
        const auto *pt1 = pureTextMenu.addAction(QStringLiteral("Only Text 1"));
        const auto *pt2 = pureTextMenu.addAction(QStringLiteral("Only Text 2"));
        manager->applyToMenu(&pureTextMenu);
        QVERIFY(pt1->icon().isNull());
        QVERIFY(pt2->icon().isNull());
        QVERIFY(!pt1->property("sparkSpacerIcon").toBool());
        QVERIFY(!pt2->property("sparkSpacerIcon").toBool());

        // 4. Stale spacers are cleared cleanly if icon-bearing action becomes hidden
        actNew->setVisible(false);
        actBig->setVisible(false);
        manager->applyToMenu(mixedMenu);
        QVERIFY(actPlain->icon().isNull());
        QVERIFY(!actPlain->property("sparkSpacerIcon").toBool());
        QVERIFY(subMenu->menuAction()->icon().isNull());
        QVERIFY(!subMenu->menuAction()->property("sparkSpacerIcon").toBool());
    }
};
