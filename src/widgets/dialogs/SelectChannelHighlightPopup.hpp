// SPDX-FileCopyrightText: 2018 Contributors to Chatterino <https://chatterino.com>
//
// SPDX-License-Identifier: MIT

#pragma once

#include <QDialog>
#include <QHBoxLayout>
#include <QStandardItemModel>
#include <QString>
#include <QVBoxLayout>

class QTableView;

namespace chatterino {

/**
 * @brief Dialog for configuring which channels a highlight phrase fires in.
 *
 * Shows a checkbox to set global/per-channel mode and a list of channel names
 * the phrase should match. Saves result back to highlightedMessages or
 * highlightedUsers settings on accept.
 */
class SelectChannelWidget : public QDialog
{
public:
    SelectChannelWidget(int selected, QString type, QWidget *parent = nullptr);

private:
    struct {
        QVBoxLayout mainLayout;
        QHBoxLayout *buttons_;
        QStandardItemModel *model_;
        QTableView *tableView_;
    } ui_;
};

/**
 * @brief Dialog for configuring which channels a highlight phrase is excluded from.
 *
 * Shows a list of channel names to exclude the phrase from. Saves result back
 * to highlightedMessages or highlightedUsers settings on accept.
 */
class ExcludeChannelWidget : public QDialog
{
public:
    ExcludeChannelWidget(int selected, QString type,
                         QWidget *parent = nullptr);

private:
    struct {
        QVBoxLayout mainLayout;
        QHBoxLayout *buttons_;
        QStandardItemModel *model_;
        QTableView *tableView_;
    } ui_;
};

}  // namespace chatterino
