// SPDX-FileCopyrightText: 2018 Contributors to Chatterino <https://chatterino.com>
//
// SPDX-License-Identifier: MIT

#include "widgets/dialogs/SelectChannelHighlightPopup.hpp"

#include "Application.hpp"
#include "controllers/highlights/HighlightPhrase.hpp"
#include "singletons/Settings.hpp"

#include <QCheckBox>
#include <QDialogButtonBox>
#include <QFrame>
#include <QHBoxLayout>
#include <QPushButton>
#include <QStandardItem>
#include <QTableView>

namespace chatterino {

namespace {

HighlightPhrase getHighlightRow(const QString &type, int selected)
{
    if (type == "messages")
    {
        return getSettings()->highlightedMessages[selected];
    }
    // else "users"
    return getSettings()->highlightedUsers[selected];
}

}  // namespace

SelectChannelWidget::SelectChannelWidget(int selected, QString type,
                                         QWidget *parent)
    : QDialog(parent)
{
    HighlightPhrase row = getHighlightRow(type, selected);

    this->setModal(true);
    this->setMinimumWidth(250);
    this->setWindowTitle("Highlight channel filter");
    this->setLayout(&this->ui_.mainLayout);
    this->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
    this->setWindowFlags(
        (this->windowFlags() & ~Qt::WindowContextHelpButtonHint) | Qt::Dialog);
    this->setAttribute(Qt::WA_DeleteOnClose);

    // Global highlight checkbox
    auto *checkbox = new QCheckBox("Fire in all channels (global)", this);

    // Separator
    QFrame *line = new QFrame(this);
    line->setFrameShape(QFrame::HLine);
    line->setFrameShadow(QFrame::Sunken);
    line->hide();

    // Add / Remove buttons
    QHBoxLayout *buttons = new QHBoxLayout();

    QPushButton *add = new QPushButton("Add", this);
    buttons->addWidget(add);
    QObject::connect(add, &QPushButton::clicked, [this] {
        auto *item = new QStandardItem("channel-name");
        this->ui_.model_->appendRow(item);
    });

    QPushButton *remove = new QPushButton("Remove", this);
    buttons->addWidget(remove);
    QObject::connect(remove, &QPushButton::clicked, [this] {
        auto selected =
            this->ui_.tableView_->selectionModel()->selectedRows(0);

        std::vector<int> rows;
        for (const auto &index : selected)
        {
            rows.push_back(index.row());
        }
        std::sort(rows.begin(), rows.end(), std::greater<int>{});
        for (int r : rows)
        {
            this->ui_.model_->removeRow(r);
        }
    });

    add->hide();
    remove->hide();
    buttons->addStretch();

    // Table
    this->ui_.model_ = new QStandardItemModel(0, 1, this);
    this->ui_.model_->setHeaderData(0, Qt::Horizontal, tr("Channels"));

    this->ui_.tableView_ = new QTableView(this);
    this->ui_.tableView_->setModel(this->ui_.model_);
    this->ui_.tableView_->setSelectionMode(
        QAbstractItemView::SingleSelection);
    this->ui_.tableView_->setSelectionBehavior(
        QAbstractItemView::SelectRows);
    this->ui_.tableView_->horizontalHeader()->setStretchLastSection(true);
    this->ui_.tableView_->verticalHeader()->setVisible(false);
    this->ui_.tableView_->hide();

    this->ui_.buttons_ = buttons;
    this->ui_.mainLayout.addWidget(checkbox);
    this->ui_.mainLayout.addWidget(line);
    this->ui_.mainLayout.addLayout(buttons);
    this->ui_.mainLayout.addWidget(this->ui_.tableView_);

    // OK / Cancel
    auto *buttonBox =
        new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel,
                             this);
    buttonBox->setCenterButtons(true);
    this->ui_.mainLayout.addWidget(buttonBox);

    // Populate existing channels
    if (row.isGlobalHighlight())
    {
        checkbox->setChecked(true);
    }
    else
    {
        checkbox->setChecked(false);
        add->show();
        remove->show();
        this->ui_.tableView_->show();
        line->show();
    }
    this->adjustSize();

    for (const auto &ch : row.getChannels())
    {
        auto *item = new QStandardItem(QString::fromStdString(ch));
        this->ui_.model_->appendRow(item);
    }

    // Checkbox toggle: show/hide per-channel controls
    QObject::connect(checkbox, &QCheckBox::stateChanged, [=](int state) {
        if (state)
        {
            add->hide();
            remove->hide();
            this->ui_.tableView_->hide();
            line->hide();
        }
        else
        {
            add->show();
            remove->show();
            this->ui_.tableView_->show();
            line->show();
        }
        this->adjustSize();
    });

    // Accept: save back
    QObject::connect(buttonBox, &QDialogButtonBox::accepted, [=]() {
        std::vector<std::string> channels;
        for (int r = 0; r < this->ui_.model_->rowCount(); ++r)
        {
            channels.push_back(
                this->ui_.model_->index(r, 0).data().toString().toStdString());
        }

        bool isGlobal = checkbox->isChecked();

        auto makeUpdated = [&](const HighlightPhrase &orig) {
            return HighlightPhrase{
                orig.getPattern(),
                orig.showInMentions(),
                orig.hasAlert(),
                orig.hasSound(),
                orig.isRegex(),
                orig.isCaseSensitive(),
                orig.getSoundUrl().toString(),
                orig.getColor(),
                isGlobal,
                isGlobal ? std::vector<std::string>{} : channels,
                orig.getExcludedChannels(),
            };
        };

        if (type == "messages")
        {
            getSettings()->highlightedMessages.insert(
                makeUpdated(row), selected);
            getSettings()->highlightedMessages.removeAt(selected + 1);
        }
        else if (type == "users")
        {
            getSettings()->highlightedUsers.insert(makeUpdated(row), selected);
            getSettings()->highlightedUsers.removeAt(selected + 1);
        }

        this->accept();
    });

    QObject::connect(buttonBox, &QDialogButtonBox::rejected, [this]() {
        this->reject();
    });
}

ExcludeChannelWidget::ExcludeChannelWidget(int selected, QString type,
                                            QWidget *parent)
    : QDialog(parent)
{
    HighlightPhrase row = getHighlightRow(type, selected);

    this->setModal(true);
    this->setMinimumWidth(250);
    this->setWindowTitle("Exclude channels from highlight");
    this->setLayout(&this->ui_.mainLayout);
    this->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Preferred);
    this->setWindowFlags(
        (this->windowFlags() & ~Qt::WindowContextHelpButtonHint) | Qt::Dialog);
    this->setAttribute(Qt::WA_DeleteOnClose);

    // Add / Remove buttons
    QHBoxLayout *buttons = new QHBoxLayout();

    QPushButton *add = new QPushButton("Add", this);
    buttons->addWidget(add);
    QObject::connect(add, &QPushButton::clicked, [this] {
        auto *item = new QStandardItem("channel-name");
        this->ui_.model_->appendRow(item);
    });

    QPushButton *remove = new QPushButton("Remove", this);
    buttons->addWidget(remove);
    QObject::connect(remove, &QPushButton::clicked, [this] {
        auto selected =
            this->ui_.tableView_->selectionModel()->selectedRows(0);

        std::vector<int> rows;
        for (const auto &index : selected)
        {
            rows.push_back(index.row());
        }
        std::sort(rows.begin(), rows.end(), std::greater<int>{});
        for (int r : rows)
        {
            this->ui_.model_->removeRow(r);
        }
    });

    buttons->addStretch();

    // Table
    this->ui_.model_ = new QStandardItemModel(0, 1, this);
    this->ui_.model_->setHeaderData(0, Qt::Horizontal, tr("Channels"));

    this->ui_.tableView_ = new QTableView(this);
    this->ui_.tableView_->setModel(this->ui_.model_);
    this->ui_.tableView_->setSelectionMode(
        QAbstractItemView::SingleSelection);
    this->ui_.tableView_->setSelectionBehavior(
        QAbstractItemView::SelectRows);
    this->ui_.tableView_->horizontalHeader()->setStretchLastSection(true);
    this->ui_.tableView_->verticalHeader()->setVisible(false);

    this->ui_.buttons_ = buttons;
    this->ui_.mainLayout.addLayout(buttons);
    this->ui_.mainLayout.addWidget(this->ui_.tableView_);

    // OK / Cancel
    auto *buttonBox =
        new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel,
                             this);
    buttonBox->setCenterButtons(true);
    this->ui_.mainLayout.addWidget(buttonBox);

    this->adjustSize();

    // Populate existing excluded channels
    for (const auto &ch : row.getExcludedChannels())
    {
        auto *item = new QStandardItem(QString::fromStdString(ch));
        this->ui_.model_->appendRow(item);
    }

    // Accept: save back
    QObject::connect(buttonBox, &QDialogButtonBox::accepted, [=]() {
        std::vector<std::string> excluded;
        for (int r = 0; r < this->ui_.model_->rowCount(); ++r)
        {
            excluded.push_back(
                this->ui_.model_->index(r, 0).data().toString().toStdString());
        }

        auto makeUpdated = [&](const HighlightPhrase &orig) {
            return HighlightPhrase{
                orig.getPattern(),
                orig.showInMentions(),
                orig.hasAlert(),
                orig.hasSound(),
                orig.isRegex(),
                orig.isCaseSensitive(),
                orig.getSoundUrl().toString(),
                orig.getColor(),
                orig.isGlobalHighlight(),
                orig.getChannels(),
                excluded,
            };
        };

        if (type == "messages")
        {
            getSettings()->highlightedMessages.insert(
                makeUpdated(row), selected);
            getSettings()->highlightedMessages.removeAt(selected + 1);
        }
        else if (type == "users")
        {
            getSettings()->highlightedUsers.insert(makeUpdated(row), selected);
            getSettings()->highlightedUsers.removeAt(selected + 1);
        }

        this->accept();
    });

    QObject::connect(buttonBox, &QDialogButtonBox::rejected, [this]() {
        this->reject();
    });
}

}  // namespace chatterino
