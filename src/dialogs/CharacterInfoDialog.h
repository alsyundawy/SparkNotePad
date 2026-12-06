#pragma once
/*
 * This file is part of SparkNotePad.
 *
 * Adapted from Notepad4 (zufuliu/notepad4) and Notepad3 (rizonesoft/Notepad3).
 *
 * SparkNotePad is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */

#ifndef CHARACTERINFODIALOG_H
#define CHARACTERINFODIALOG_H

#include <QDialog>
#include "CharacterInfo.h"

namespace Ui {
class CharacterInfoDialog;
}

class CharacterInfoDialog : public QDialog {
    Q_OBJECT

public:
    explicit CharacterInfoDialog(const CharacterInfo::Details &details, QWidget *parent = nullptr);
    ~CharacterInfoDialog() override;

private slots:
    void copyCharacter() const;
    void copyCodePoint() const;
    void copyUtf8() const;
    void copyHtmlEntity() const;

private:
    Ui::CharacterInfoDialog *ui;
    CharacterInfo::Details m_details;
};

#endif  // CHARACTERINFODIALOG_H
