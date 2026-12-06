/*
 * This file is part of SparkNotePad.
 *
 * Copyright 2026 Harry Dertin Sutisna Alsyundawy <alsyundawy@gmail.com>
 * https://github.com/alsyundawy/SparkNotePad
 * ALSYUNDAWY IT SOLUTION <https://alsyundawy.com>
 *
 * SparkNotePad is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */

#include "MyersDiffEngine.h"

#include <QCoreApplication>
#include <QLatin1Char>
#include <QStringList>
#include <algorithm>
#include <vector>

namespace {
constexpr qint64 kMaxHirschbergWorkCells = 80000000LL;
constexpr int kMaxFallbackDiffLines = 25000;

using DiffOp = MyersDiffEngine::DiffOp;
using DiffLine = MyersDiffEngine::DiffLine;

void appendEqual(QVector<DiffLine> &out, const QStringList &linesA, const QStringList &linesB, int idxA, int idxB) {
    DiffLine dl;
    dl.op = DiffOp::Equal;
    dl.lineA = idxA;
    dl.lineB = idxB;
    dl.textA = linesA[idxA];
    dl.textB = linesB[idxB];
    out.append(dl);
}

void appendDelete(QVector<DiffLine> &out, const QStringList &linesA, int idxA) {
    DiffLine dl;
    dl.op = DiffOp::Delete;
    dl.lineA = idxA;
    dl.lineB = -1;
    dl.textA = linesA[idxA];
    out.append(dl);
}

void appendInsert(QVector<DiffLine> &out, const QStringList &linesB, int idxB) {
    DiffLine dl;
    dl.op = DiffOp::Insert;
    dl.lineA = -1;
    dl.lineB = idxB;
    dl.textB = linesB[idxB];
    out.append(dl);
}

// Computes the last DP row of LCS(linesA[a0..a1), linesB[b0..b1)) in O(b1 - b0) space
std::vector<int> computeLcsLastRowForward(const QStringList &linesA, int a0, int a1, const QStringList &linesB, int b0,
                                          int b1) {
    const int m = b1 - b0;
    std::vector<int> prev(static_cast<size_t>(m) + 1U, 0);
    std::vector<int> curr(static_cast<size_t>(m) + 1U, 0);
    for (int i = a0; i < a1; ++i) {
        for (int j = 0; j < m; ++j) {
            const size_t jj = static_cast<size_t>(j);
            if (linesA[i] == linesB[b0 + j]) {
                curr[jj + 1U] = prev[jj] + 1;
            } else {
                curr[jj + 1U] = std::max(curr[jj], prev[jj + 1U]);
            }
        }
        std::swap(prev, curr);
        std::fill(curr.begin(), curr.end(), 0);
    }
    return prev;
}

// Computes the reverse DP row of LCS(linesA[a0..a1), linesB[b0..b1)) indexed by split offset in [0..b1-b0]
std::vector<int> computeLcsLastRowBackward(const QStringList &linesA, int a0, int a1, const QStringList &linesB, int b0,
                                           int b1) {
    const int m = b1 - b0;
    std::vector<int> prev(static_cast<size_t>(m) + 1U, 0);
    std::vector<int> curr(static_cast<size_t>(m) + 1U, 0);
    for (int i = a1 - 1; i >= a0; --i) {
        for (int j = m - 1; j >= 0; --j) {
            const size_t jj = static_cast<size_t>(j);
            if (linesA[i] == linesB[b0 + j]) {
                curr[jj] = prev[jj + 1U] + 1;
            } else {
                curr[jj] = std::max(curr[jj + 1U], prev[jj]);
            }
        }
        std::swap(prev, curr);
        std::fill(curr.begin(), curr.end(), 0);
    }
    return prev;
}

struct DiffSpan {
    int a0;
    int a1;
    int b0;
    int b1;
};

void hirschbergDiff(const QStringList &linesA, int initA0, int initA1, const QStringList &linesB, int initB0,
                    int initB1, QVector<DiffLine> &rawDiff) {
    std::vector<DiffSpan> workStack;
    workStack.push_back({initA0, initA1, initB0, initB1});

    while (!workStack.empty()) {
        const auto [a0, a1, b0, b1] = workStack.back();
        workStack.pop_back();

        const int n = a1 - a0;
        const int m = b1 - b0;

        if (n <= 0) {
            for (int j = b0; j < b1; ++j) {
                appendInsert(rawDiff, linesB, j);
            }
            continue;
        }
        if (m <= 0) {
            for (int i = a0; i < a1; ++i) {
                appendDelete(rawDiff, linesA, i);
            }
            continue;
        }
        if (n == 1) {
            const auto matchIt = std::find(linesB.cbegin() + b0, linesB.cbegin() + b1, linesA[a0]);
            const int matchJ = (matchIt != linesB.cbegin() + b1) ? static_cast<int>(matchIt - linesB.cbegin()) : -1;
            if (matchJ >= 0) {
                for (int j = b0; j < matchJ; ++j) {
                    appendInsert(rawDiff, linesB, j);
                }
                appendEqual(rawDiff, linesA, linesB, a0, matchJ);
                for (int j = matchJ + 1; j < b1; ++j) {
                    appendInsert(rawDiff, linesB, j);
                }
            } else {
                appendDelete(rawDiff, linesA, a0);
                for (int j = b0; j < b1; ++j) {
                    appendInsert(rawDiff, linesB, j);
                }
            }
            continue;
        }
        if (m == 1) {
            const auto matchIt = std::find(linesA.cbegin() + a0, linesA.cbegin() + a1, linesB[b0]);
            const int matchI = (matchIt != linesA.cbegin() + a1) ? static_cast<int>(matchIt - linesA.cbegin()) : -1;
            if (matchI >= 0) {
                for (int i = a0; i < matchI; ++i) {
                    appendDelete(rawDiff, linesA, i);
                }
                appendEqual(rawDiff, linesA, linesB, matchI, b0);
                for (int i = matchI + 1; i < a1; ++i) {
                    appendDelete(rawDiff, linesA, i);
                }
            } else {
                for (int i = a0; i < a1; ++i) {
                    appendDelete(rawDiff, linesA, i);
                }
                appendInsert(rawDiff, linesB, b0);
            }
            continue;
        }

        const int aMid = a0 + (n / 2);
        const std::vector<int> fwd = computeLcsLastRowForward(linesA, a0, aMid, linesB, b0, b1);
        const std::vector<int> bwd = computeLcsLastRowBackward(linesA, aMid, a1, linesB, b0, b1);

        int bestOffset = 0;
        int bestScore = -1;
        for (int j = 0; j <= m; ++j) {
            const int score = fwd[static_cast<size_t>(j)] + bwd[static_cast<size_t>(j)];
            if (score > bestScore) {
                bestScore = score;
                bestOffset = j;
            }
        }

        const int bMid = b0 + bestOffset;
        workStack.push_back({aMid, a1, bMid, b1});
        workStack.push_back({a0, aMid, b0, bMid});
    }
}
}  // namespace

MyersDiffEngine::DiffResult MyersDiffEngine::compare(const QString &textA, const QString &textB) {
    DiffResult result;
    const QStringList linesA = textA.split(QLatin1Char('\n'));
    const QStringList linesB = textB.split(QLatin1Char('\n'));

    bool truncated = false;
    result.lines = computeLcs(linesA, linesB, &truncated);
    result.isTruncated = truncated;
    if (truncated) {
        result.warningMessage = QCoreApplication::translate(
            "MyersDiffEngine", "Diff exceeded linear computation budget and was safely bounded.");
    }

    for (const auto &line : result.lines) {
        if (line.op == DiffOp::Insert) {
            result.additions++;
            result.hasDifferences = true;
        } else if (line.op == DiffOp::Delete) {
            result.deletions++;
            result.hasDifferences = true;
        } else if (line.op == DiffOp::Modify) {
            result.modifications++;
            result.hasDifferences = true;
        }
    }

    return result;
}

QVector<MyersDiffEngine::DiffLine> MyersDiffEngine::computeLcs(const QStringList &linesA, const QStringList &linesB,
                                                               bool *truncated) {
    if (truncated) {
        *truncated = false;
    }

    const int n = static_cast<int>(linesA.size());
    const int m = static_cast<int>(linesB.size());

    int prefixLen = 0;
    while (prefixLen < n && prefixLen < m && linesA[prefixLen] == linesB[prefixLen]) {
        ++prefixLen;
    }

    int suffixLen = 0;
    while (suffixLen < (n - prefixLen) && suffixLen < (m - prefixLen) &&
           linesA[n - 1 - suffixLen] == linesB[m - 1 - suffixLen]) {
        ++suffixLen;
    }

    QVector<DiffLine> rawDiff;
    rawDiff.reserve(std::min(n + m, 131072));

    for (int i = 0; i < prefixLen; ++i) {
        appendEqual(rawDiff, linesA, linesB, i, i);
    }

    const int a0 = prefixLen;
    const int a1 = n - suffixLen;
    const int b0 = prefixLen;
    const int b1 = m - suffixLen;
    const int nMid = std::max(0, a1 - a0);
    const int mMid = std::max(0, b1 - b0);
    const qint64 workCells = static_cast<qint64>(nMid) * static_cast<qint64>(mMid);

    if (workCells > kMaxHirschbergWorkCells && nMid > 1 && mMid > 1) {
        if (truncated) {
            *truncated = true;
        }
        const int aLimit = std::min(a1, a0 + kMaxFallbackDiffLines);
        const int bLimit = std::min(b1, b0 + kMaxFallbackDiffLines);
        for (int i = a0; i < aLimit; ++i) {
            appendDelete(rawDiff, linesA, i);
        }
        for (int j = b0; j < bLimit; ++j) {
            appendInsert(rawDiff, linesB, j);
        }
    } else {
        hirschbergDiff(linesA, a0, a1, linesB, b0, b1, rawDiff);
    }

    for (int k = 0; k < suffixLen; ++k) {
        appendEqual(rawDiff, linesA, linesB, (n - suffixLen) + k, (m - suffixLen) + k);
    }

    // Post-process to group consecutive Delete + Insert into Modify
    QVector<DiffLine> processed;
    processed.reserve(rawDiff.size());
    for (int idx = 0; idx < rawDiff.size(); ++idx) {
        if (idx + 1 < rawDiff.size() && rawDiff[idx].op == DiffOp::Delete && rawDiff[idx + 1].op == DiffOp::Insert) {
            DiffLine mod;
            mod.op = DiffOp::Modify;
            mod.lineA = rawDiff[idx].lineA;
            mod.lineB = rawDiff[idx + 1].lineB;
            mod.textA = rawDiff[idx].textA;
            mod.textB = rawDiff[idx + 1].textB;
            processed.append(mod);
            idx++;
        } else {
            processed.append(rawDiff[idx]);
        }
    }

    return processed;
}
