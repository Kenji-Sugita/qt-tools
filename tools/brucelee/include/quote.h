#pragma once

// A short excerpt or an explicitly labeled editorial summary.
struct Quote
{
    const char *english;
    const char *japanese;
    const char *sourceTitle;
    const char *sourceUrl;
    bool isSummary = false;
    const char *sourceKind = "公式記事";
    const char *interpretation1 = nullptr;
    const char *interpretation2 = nullptr;
    const char *idiomaticJapanese = nullptr; // Optional; nullptr means no separate idiomatic translation.
};
