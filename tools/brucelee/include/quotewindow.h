#pragma once

#include <QWidget>

class QButtonGroup;
class QLabel;
class QPushButton;

class QuoteWindow final : public QWidget
{
public:
    explicit QuoteWindow(QWidget *parent = nullptr);

private:
    void showQuote(int index);
    void updateReading();

    int m_index = 0;
    int m_readingMode = 0;
    QLabel *m_english;
    QLabel *m_japanese;
    QLabel *m_position;
    QLabel *m_source;
    QLabel *m_readingNote;
    QPushButton *m_translationButton;
    QPushButton *m_idiomaticButton;
    QButtonGroup *m_readingGroup;
};
