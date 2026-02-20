#include "widgets/settingspages/TechnorinoPage.hpp"

#include "Application.hpp"
#include "common/Literals.hpp"
#include "providers/twitch/TwitchIrcServer.hpp"
#include "singletons/CrashHandler.hpp"
#include "singletons/Fonts.hpp"
#include "singletons/NativeMessaging.hpp"
#include "singletons/Paths.hpp"
#include "singletons/Settings.hpp"
#include "util/Helpers.hpp"
#include "widgets/BaseWindow.hpp"
#include "widgets/settingspages/GeneralPageView.hpp"
#include "widgets/settingspages/SettingWidget.hpp"

#include <magic_enum/magic_enum.hpp>
#include <QDesktopServices>
#include <QFileDialog>
#include <QFontDialog>
#include <QLabel>
#include <QScrollArea>

namespace {

using namespace chatterino;
using namespace literals;

#ifdef Q_OS_WIN
const QString META_KEY = u"Windows"_s;
#else
const QString META_KEY = u"Meta"_s;
#endif

void addKeyboardModifierSetting(GeneralPageView &layout, const QString &title,
                                EnumSetting<Qt::KeyboardModifier> &setting)
{
    layout.addDropdown<std::underlying_type<Qt::KeyboardModifier>::type>(
        title, {"None", "Shift", "Control", "Alt", META_KEY}, setting,
        [](int index) {
            switch (index)
            {
                case Qt::ShiftModifier:
                    return 1;
                case Qt::ControlModifier:
                    return 2;
                case Qt::AltModifier:
                    return 3;
                case Qt::MetaModifier:
                    return 4;
                default:
                    return 0;
            }
        },
        [](DropdownArgs args) {
            switch (args.index)
            {
                case 1:
                    return Qt::ShiftModifier;
                case 2:
                    return Qt::ControlModifier;
                case 3:
                    return Qt::AltModifier;
                case 4:
                    return Qt::MetaModifier;
                default:
                    return Qt::NoModifier;
            }
        },
        false);
}
}  // namespace

namespace chatterino {

TechnorinoPage::TechnorinoPage()
{
    auto *y = new QVBoxLayout;
    auto *x = new QHBoxLayout;
    auto *view = GeneralPageView::withNavigation(this);
    this->view_ = view;
    x->addWidget(view);
    auto *z = new QFrame;
    z->setLayout(x);
    y->addWidget(z);
    this->setLayout(y);

    this->initLayout(*view);

    this->initExtra();
}

bool TechnorinoPage::filterElements(const QString &query)
{
    if (this->view_)
    {
        return this->view_->filterElements(query) || query.isEmpty();
    }
    else
    {
        return false;
    }
}

void TechnorinoPage::initLayout(GeneralPageView &layout)
{
    auto &s = *getSettings();

    layout.addTitle("Chat");
    // SettingWidget::checkbox("", s.hideModerated)->setTooltip("")->addTo(layout);
    SettingWidget::checkbox(
        "Show placeholder in text input box (requires restart)",
        s.showTextInputPlaceholder)
        ->setTooltip("Show placeholder in text input box (requires restart)")
        ->addTo(layout);
    SettingWidget::checkbox("Convert #text to channel links", s.channelLinks)
        ->setTooltip("Convert #text to channel links")
        ->addTo(layout);

    layout.addTitle("Usercard");
    SettingWidget::checkbox(
        "Show ban reason in usercard (requires restart)", s.showBannedReason)
        ->setTooltip("Requires restart to show ban reason label")
        ->addTo(layout);
    SettingWidget::checkbox(
        "Show user bio in usercard (requires restart)", s.showUserBio)
        ->setTooltip("Requires restart to show bio label")
        ->addTo(layout);

    layout.addTitle("Tab Completion");
    SettingWidget::checkbox("Lowercase tab-completed usernames",
                            s.lowercaseUsernames)
        ->setTooltip("Insert @username in lowercase when tab-completing")
        ->addTo(layout);
    SettingWidget::checkbox("7TV emotes in completion", s.enable7TVCompletion)
        ->setTooltip("Include 7TV emotes in tab completion")
        ->addTo(layout);
    SettingWidget::checkbox("BTTV emotes in completion",
                            s.enableBTTVCompletion)
        ->setTooltip("Include BetterTTV emotes in tab completion")
        ->addTo(layout);
    SettingWidget::checkbox("FFZ emotes in completion", s.enableFFZCompletion)
        ->setTooltip("Include FrankerFaceZ emotes in tab completion")
        ->addTo(layout);

    layout.addTitle("Miscellaneous");
    SettingWidget::checkbox("Fake messages as webchat", s.fakeWebChat)
        ->setTooltip("Fake messages as webchat")
        ->addTo(layout);
    SettingWidget::checkbox("Use bot limits for messages",
                            s.useBotLimitsMessage)
        ->setTooltip("Use bot limits for messages")
        ->addTo(layout);
    SettingWidget::checkbox("Use bot limits for JOINs", s.useBotLimitsJoin)
        ->setTooltip("Use bot limits for JOINs")
        ->addTo(layout);
    SettingWidget::intInput("High rate limit delay (ms)",
                            s.twitchHighRateLimitDelay,
                            {
                                .min = 50,
                                .max = 5000,
                                .singleStep = 50,
                                .suffix = u" ms"_s,
                            })
        ->setTooltip("Minimum delay between messages when you have mod/high "
                     "rate limits (default: 100ms)")
        ->addTo(layout);
    SettingWidget::intInput("Low rate limit delay (ms)",
                            s.twitchLowRateLimitDelay,
                            {
                                .min = 50,
                                .max = 5000,
                                .singleStep = 50,
                                .suffix = u" ms"_s,
                            })
        ->setTooltip("Minimum delay between messages in normal channels "
                     "(default: 1100ms)")
        ->addTo(layout);
    SettingWidget::checkbox(
        "Enable. Required for abnormal nonce and webchat detection to work!",
        s.nonceFuckeryEnabled)
        ->setTooltip("Enable. Required for abnormal nonce and webchat "
                     "detection to work!")
        ->addTo(layout);
    SettingWidget::checkbox("Abnormal nonce detection",
                            s.abnormalNonceDetection)
        ->setTooltip("Abnormal nonce detection")
        ->addTo(layout);

    layout.addTitle("Client detection");
    SettingWidget::checkbox("Client detection highlights. ",
                            s.normalNonceDetection)
        ->setTooltip("Highlights messages sent from specified clients "
                     "using the specified color below.")
        ->addTo(layout);
    SettingWidget::colorButton("Webchat color", getSettings()->webchatColor)
        ->addTo(layout);
    SettingWidget::colorButton("Android color", getSettings()->androidColor)
        ->addTo(layout);
    SettingWidget::colorButton("iOS color", getSettings()->iosColor)
        ->addTo(layout);

    SettingWidget::checkbox("Watching tab live sound", s.watchingTabLiveSound)
        ->setTooltip("Watching tab live sound")
        ->addTo(layout);
    SettingWidget::checkbox("Auto detach watching tab (~10s timeout)",
                            s.autoDetachLiveTab)
        ->setTooltip("Auto detach watching tab (~10s timeout)")
        ->addTo(layout);
    SettingWidget::checkbox("Markdown parsing (Experimental)",
                            s.markdownParsing)
        ->setTooltip("Markdown parsing (Experimental)")
        ->addTo(layout);

    layout.addTitle("Rainbow Username Colors");
    SettingWidget::checkbox("Enable rainbow colors", s.rainbowMessages)
        ->setTooltip(
            "Rotate your username color on every message you send")
        ->addTo(layout);
    SettingWidget::intInput("Speed (hue step per message)", s.rainbowSpeed,
                            {
                                .min = 1,
                                .max = 180,
                                .singleStep = 5,
                            })
        ->setTooltip("How many degrees to advance the hue each message")
        ->addTo(layout);
    SettingWidget::intInput("Starting hue (0-359)", s.rainbowStartingHue,
                            {
                                .min = 0,
                                .max = 359,
                                .singleStep = 10,
                            })
        ->setTooltip("Starting hue angle on the color wheel")
        ->addTo(layout);
    SettingWidget::intInput("Saturation %", s.rainbowSaturation,
                            {
                                .min = 0,
                                .max = 100,
                                .singleStep = 5,
                            })
        ->setTooltip(
            "Color saturation (only used with hex/prime color mode)")
        ->addTo(layout);
    SettingWidget::intInput("Lightness %", s.rainbowLight,
                            {
                                .min = 0,
                                .max = 100,
                                .singleStep = 5,
                            })
        ->setTooltip(
            "Color lightness (only used with hex/prime color mode)")
        ->addTo(layout);
    SettingWidget::checkbox("Use hex colors (requires Turbo/Prime)",
                            s.rainbowMessagesPrime)
        ->setTooltip(
            "Use arbitrary hex colors instead of named Twitch colors. "
            "Requires a Turbo or Prime subscription.")
        ->addTo(layout);
    SettingWidget::checkbox("Per-channel whitelist", s.allowRainbowChannels)
        ->setTooltip("Only apply rainbow colors in whitelisted channels")
        ->addTo(layout);
    SettingWidget::lineEdit("Channels (comma-separated)", s.rainbowChannels,
                            "e.g. channel1,channel2")
        ->setTooltip(
            "Comma-separated list of channels to apply rainbow colors in")
        ->addTo(layout);

    layout.addTitle("Default Color (F2)");
    SettingWidget::checkbox("Restore default color when rainbow disabled",
                            s.enableDefaultColor)
        ->setTooltip(
            "Automatically restore your default username color when "
            "rainbow is turned off")
        ->addTo(layout);
    SettingWidget::lineEdit("Default color (hex or Twitch color name)",
                            s.defaultColor, "e.g. #FF4500 or Red")
        ->setTooltip("The color to restore when rainbow is disabled")
        ->addTo(layout);

    layout.addStretch();

    // invisible element for width
    auto *inv = new BaseWidget(this);
    //    inv->setScaleIndependantWidth(600);
    layout.addWidget(inv);
}

void TechnorinoPage::initExtra()
{
    /// update cache path
    if (this->cachePath_)
    {
        getSettings()->cachePath.connect(
            [cachePath = this->cachePath_](const auto &, auto) mutable {
                QString newPath = getApp()->getPaths().cacheDirectory();

                QString pathShortened = "Current location: <a href=\"file:///" +
                                        newPath + "\">" +
                                        shortenString(newPath, 50) + "</a>";

                cachePath->setText(pathShortened);
                cachePath->setToolTip(newPath);
            });
    }
}

}  // namespace chatterino
