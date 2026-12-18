#include "quotewindow.h"
#include "quotes.h"

#include <QButtonGroup>
#include <QScrollArea>
#include <QSignalBlocker>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <iterator>

QuoteWindow::QuoteWindow(QWidget *parent)
    : QWidget(parent)
    , m_english(new QLabel(this))
    , m_japanese(new QLabel(this))
    , m_position(new QLabel(this))
    , m_source(new QLabel(this))
    , m_readingNote(new QLabel(this))
    , m_translationButton(new QPushButton(QStringLiteral("直訳"), this))
    , m_idiomaticButton(new QPushButton(QStringLiteral("意訳"), this))
    , m_readingGroup(new QButtonGroup(this))
{
    setWindowTitle(QStringLiteral("Bruce Lee — 名言"));
    resize(800, 640);
    setMinimumSize(540, 480);
    setObjectName(QStringLiteral("quoteWindow"));
    setStyleSheet(QStringLiteral(R"(
        QWidget#quoteWindow { background: #171819; color: #f5f2e9; }
        QLabel { color: #f5f2e9; background: transparent; }
        QLabel#title { color: #f2c94c; font-size: 14px; font-weight: 700; }
        QLabel#english { font-size: 32px; font-weight: 600; }
        QLabel#japanese { color: #d4d1c8; font-size: 19px; }
        QLabel#muted { color: #a6a69f; font-size: 12px; }
        QFrame#rule { background: #f2c94c; border: none; }
        QPushButton { background: #292b2d; color: #f5f2e9; border: 1px solid #555651;
                      border-radius: 8px; padding: 12px 24px; font-size: 14px; }
        QScrollArea { border: none; background: transparent; }
        QWidget#readingContent { background: #171819; }
        QPushButton:checked { background: #f2c94c; color: #171819; }
        QPushButton:hover { background: #3c3e3f; }
        QPushButton:pressed { background: #494b4c; }
        QPushButton:focus { border: 2px solid #f5f2e9; }
        QPushButton:disabled { background: #222426; color: #777872; border-color: #383a3b; }
        QPushButton#next { background: #f2c94c; color: #171819; border-color: #f2c94c; }
        QPushButton#next:hover { background: #ffdc6a; }
        QPushButton#next:pressed { background: #d5ad35; }
    )"));

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(40, 32, 40, 28);
    layout->setSpacing(18);
    auto *title = new QLabel(QStringLiteral("BRUCE LEE  /  ブルース・リー"), this);
    title->setObjectName(QStringLiteral("title"));
    layout->addWidget(title);
    auto *rule = new QFrame(this);
    rule->setObjectName(QStringLiteral("rule"));
    rule->setFixedSize(48, 3);
    layout->addWidget(rule);
    auto *modes = new QHBoxLayout;
    m_readingGroup->setExclusive(true);
    auto *firstInterpretation = new QPushButton(QStringLiteral("解釈1"), this);
    auto *secondInterpretation = new QPushButton(QStringLiteral("解釈2"), this);
    int mode = 0;
    for (auto *button : {m_translationButton, m_idiomaticButton, firstInterpretation, secondInterpretation}) {
        button->setCheckable(true);
        button->setStyleSheet(QStringLiteral("padding: 12px 14px;"));
        m_readingGroup->addButton(button, mode++);
        modes->addWidget(button);
    }
    m_translationButton->setChecked(true);
    layout->addLayout(modes);
    connect(m_readingGroup, &QButtonGroup::idToggled, this, [this](int id, bool checked) {
        if (!checked)
            return;
        m_readingMode = id;
        updateReading();
    });

    auto *scroll = new QScrollArea(this);
    scroll->setWidgetResizable(true);
    scroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    auto *content = new QWidget;
    content->setObjectName(QStringLiteral("readingContent"));
    auto *reading = new QVBoxLayout(content);
    reading->setContentsMargins(0, 12, 12, 12);
    reading->setSpacing(18);
    m_english->setObjectName(QStringLiteral("english"));
    m_japanese->setObjectName(QStringLiteral("japanese"));
    m_readingNote->setObjectName(QStringLiteral("muted"));
    for (auto *label : {m_english, m_readingNote, m_japanese}) {
        label->setWordWrap(true);
        label->setTextFormat(Qt::PlainText);
        label->setTextInteractionFlags(Qt::TextSelectableByMouse);
        reading->addWidget(label);
    }
    reading->addStretch();
    scroll->setWidget(content);
    layout->addWidget(scroll, 1);
    m_source->setObjectName(QStringLiteral("muted"));
    m_source->setWordWrap(true);
    m_source->setTextFormat(Qt::PlainText);
    layout->addWidget(m_source);

    auto *navigation = new QHBoxLayout;
    auto *previous = new QPushButton(QStringLiteral("← 前へ"), this);
    auto *next = new QPushButton(QStringLiteral("次へ →"), this);
    previous->setAccessibleName(QStringLiteral("前の名言"));
    next->setAccessibleName(QStringLiteral("次の名言"));
    next->setObjectName(QStringLiteral("next"));
    m_position->setObjectName(QStringLiteral("muted"));
    m_position->setAlignment(Qt::AlignCenter);
    navigation->addWidget(previous);
    navigation->addStretch();
    navigation->addWidget(m_position);
    navigation->addStretch();
    navigation->addWidget(next);
    layout->addLayout(navigation);

    connect(previous, &QPushButton::clicked, this, [this] { showQuote(m_index - 1); });
    connect(next, &QPushButton::clicked, this, [this] { showQuote(m_index + 1); });
    showQuote(0);
}

void QuoteWindow::showQuote(int index)
{
    const int count = static_cast<int>(std::size(quotes));
    m_index = (index + count) % count;
    m_english->setText(QString::fromUtf8(quotes[m_index].english));
    updateReading();
    const auto &quote = quotes[m_index];
    m_source->setText(QStringLiteral("%1 · %2\n%3\n%4")
        .arg(quote.isSummary ? QStringLiteral("要約 / Summary") : QStringLiteral("短い引用 / Excerpt"),
             QString::fromUtf8(quote.sourceKind),
             QString::fromUtf8(quote.sourceTitle),
             quote.isSummary ? QStringLiteral("英語・日本語とも編集要約（原文の引用ではありません）")
                             : QStringLiteral("日本語は本アプリ独自訳")));
    m_source->setToolTip(QString::fromUtf8(quote.sourceUrl));
    m_position->setText(QStringLiteral("%1 / %2").arg(m_index + 1).arg(count));
}

void QuoteWindow::updateReading()
{
    const auto &quote = quotes[m_index];
    m_translationButton->setText(quote.isSummary ? QStringLiteral("日本語要約") : QStringLiteral("直訳"));
    m_idiomaticButton->setVisible(!quote.isSummary);
    const bool hasIdiomatic = !quote.isSummary && quote.idiomaticJapanese && *quote.idiomaticJapanese;
    const QString unavailableReason = !quote.isSummary && !hasIdiomatic
        ? QStringLiteral("直訳で意味が伝わるため、意訳は設けていません") : QString();
    m_idiomaticButton->setEnabled(hasIdiomatic);
    m_idiomaticButton->setToolTip(unavailableReason);
    m_idiomaticButton->setAccessibleDescription(unavailableReason);
    // Preserve the requested mode while showing a translation when no idiomatic text exists.
    const int visibleMode = !hasIdiomatic && m_readingMode == 1 ? 0 : m_readingMode;
    const QSignalBlocker blocker(m_readingGroup);
    m_readingGroup->button(visibleMode)->setChecked(true);
    if (visibleMode == 0) {
        m_japanese->setText(QString::fromUtf8(quote.japanese));
        m_readingNote->setText(quote.isSummary ? QStringLiteral("日本語要約（編集文）")
                                             : QStringLiteral("直訳（本アプリ独自訳）"));
    } else if (visibleMode == 1) {
        m_japanese->setText(QString::fromUtf8(quote.idiomaticJapanese));
        m_readingNote->setText(QStringLiteral("意訳（解釈を含む本アプリ独自訳）"));
    } else {
        m_japanese->setText(QString::fromUtf8(visibleMode == 2 ? quote.interpretation1 : quote.interpretation2));
        m_readingNote->setText(QStringLiteral("解釈%1：本アプリの編集案\n本人の発言・公式見解ではありません")
            .arg(visibleMode - 1));
    }
    if (!unavailableReason.isEmpty())
        m_readingNote->setText(m_readingNote->text() + QLatin1Char('\n') + unavailableReason);
}
