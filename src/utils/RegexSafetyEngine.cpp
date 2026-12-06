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

#include "RegexSafetyEngine.h"

#include <QCoreApplication>
#include <QElapsedTimer>
#include <QStringList>
#include <vector>

namespace {
bool isQuantifierStart(QChar ch) {
    return ch == QLatin1Char('+') || ch == QLatin1Char('*') || ch == QLatin1Char('{');
}

QStringList splitTopLevelAlternatives(const QString &groupInner) {
    QStringList branches;
    QString current;
    int depth = 0;
    bool inCharClass = false;
    qsizetype i = 0;
    if (groupInner.startsWith(QStringLiteral("?:"))) {
        i = 2;
    }
    for (; i < groupInner.size(); ++i) {
        const QChar ch = groupInner.at(i);
        if (ch == QLatin1Char('\\')) {
            current.append(ch);
            if (i + 1 < groupInner.size()) {
                ++i;
                current.append(groupInner.at(i));
            }
            continue;
        }
        if (ch == QLatin1Char('[') && !inCharClass) {
            inCharClass = true;
            current.append(ch);
            continue;
        }
        if (ch == QLatin1Char(']') && inCharClass) {
            inCharClass = false;
            current.append(ch);
            continue;
        }
        if (!inCharClass) {
            if (ch == QLatin1Char('(')) {
                ++depth;
            } else if (ch == QLatin1Char(')') && depth > 0) {
                --depth;
            } else if (ch == QLatin1Char('|') && depth == 0) {
                branches.append(current);
                current.clear();
                continue;
            }
        }
        current.append(ch);
    }
    branches.append(current);
    return branches;
}

bool containsInnerQuantifier(const QString &expr) {
    bool inCharClass = false;
    for (qsizetype i = 0; i < expr.size(); ++i) {
        const QChar ch = expr.at(i);
        if (ch == QLatin1Char('\\')) {
            ++i;
            continue;
        }
        if (ch == QLatin1Char('[') && !inCharClass) {
            inCharClass = true;
            continue;
        }
        if (ch == QLatin1Char(']') && inCharClass) {
            inCharClass = false;
            continue;
        }
        if (!inCharClass && isQuantifierStart(ch)) {
            return true;
        }
    }
    return false;
}

bool branchesOverlapInQuantifiedGroup(const QStringList &branches) {
    for (qsizetype i = 0; i < branches.size(); ++i) {
        const QString &a = branches.at(i);
        if (a.isEmpty()) {
            return true;
        }
        for (qsizetype j = i + 1; j < branches.size(); ++j) {
            const QString &b = branches.at(j);
            if (b.isEmpty()) {
                return true;
            }
            if (a == b || a.startsWith(b) || b.startsWith(a)) {
                return true;
            }
            if (a.contains(QLatin1Char('.')) || b.contains(QLatin1Char('.'))) {
                return true;
            }
        }
    }
    return false;
}

bool hasQuantifiedGroupHazard(const QString &pattern, QString *description) {
    std::vector<qsizetype> openPositions;
    bool inCharClass = false;

    for (qsizetype i = 0; i < pattern.size(); ++i) {
        const QChar ch = pattern.at(i);
        if (ch == QLatin1Char('\\')) {
            ++i;
            continue;
        }
        if (ch == QLatin1Char('[') && !inCharClass) {
            inCharClass = true;
            continue;
        }
        if (ch == QLatin1Char(']') && inCharClass) {
            inCharClass = false;
            continue;
        }
        if (inCharClass) {
            continue;
        }
        if (ch == QLatin1Char('(')) {
            openPositions.push_back(i);
            continue;
        }
        if (ch == QLatin1Char(')') && !openPositions.empty()) {
            const qsizetype openIdx = openPositions.back();
            openPositions.pop_back();
            if (i + 1 < pattern.size() && isQuantifierStart(pattern.at(i + 1))) {
                const QString inner = pattern.mid(openIdx + 1, i - openIdx - 1);
                if (containsInnerQuantifier(inner)) {
                    if (description) {
                        *description = QCoreApplication::translate(
                            "RegexSafetyEngine",
                            "Catastrophic backtracking vulnerability detected: nested quantifiers inside group can "
                            "hang the application (ReDoS).");
                    }
                    return true;
                }
                const QStringList branches = splitTopLevelAlternatives(inner);
                if (branches.size() > 1 && branchesOverlapInQuantifiedGroup(branches)) {
                    if (description) {
                        *description = QCoreApplication::translate(
                            "RegexSafetyEngine",
                            "Ambiguous alternation under repetition quantifier can cause exponential backtracking "
                            "(ReDoS).");
                    }
                    return true;
                }
            }
        }
    }
    return false;
}
}  // namespace

bool RegexSafetyEngine::isSafeRegex(const QString &pattern, QString *vulnerabilityDescription) {
    if (pattern.isEmpty()) {
        return true;
    }

    if (hasQuantifiedGroupHazard(pattern, vulnerabilityDescription)) {
        return false;
    }

    // Detect nested exponential quantifiers as defense-in-depth
    static const QRegularExpression kNestedQuantifier(QStringLiteral(R"(\([^\)\\]*[\+\*]\s*\)\s*[\+\*\{])"));
    if (const auto match = kNestedQuantifier.match(pattern); match.hasMatch()) {
        if (vulnerabilityDescription) {
            *vulnerabilityDescription =
                QCoreApplication::translate("RegexSafetyEngine",
                                            "Catastrophic backtracking vulnerability detected: nested quantifiers "
                                            "'(%1)' can cause application hang (ReDoS).")
                    .arg(match.captured(0));
        }
        return false;
    }

    // Detect nested range quantifiers: (x{1,5})+ or (x+){2,}
    static const QRegularExpression kNestedRangeQuantifier(QStringLiteral(R"(\([^\)\\]*\{\d+,?\d*\}\s*\)\s*[\+\*\{])"));
    if (const auto match = kNestedRangeQuantifier.match(pattern); match.hasMatch()) {
        if (vulnerabilityDescription) {
            *vulnerabilityDescription = QCoreApplication::translate(
                "RegexSafetyEngine", "Exponential nested range quantifier detected in regex pattern.");
        }
        return false;
    }

    // Detect wildcard nested loops: (.*[a-z])+, (.+[0-9])*
    static const QRegularExpression kWildcardNestedLoop(QStringLiteral(R"(\(\s*\.[*+]\s*[^)]*\)\s*[\+\*])"));
    if (const auto match = kWildcardNestedLoop.match(pattern); match.hasMatch()) {
        if (vulnerabilityDescription) {
            *vulnerabilityDescription = QCoreApplication::translate(
                "RegexSafetyEngine", "High-risk wildcard repetition loop detected in pattern.");
        }
        return false;
    }

    return true;
}

bool RegexSafetyEngine::executeWithTimeout(const std::function<void()> &operation, int timeoutMs) {
    if (!operation) {
        return false;
    }

    QElapsedTimer timer;
    timer.start();

    operation();

    return timer.elapsed() <= timeoutMs;
}

QString RegexSafetyEngine::buildFuzzySubsequencePattern(const QString &query) {
    if (query.isEmpty()) {
        return QString();
    }

    const QString trimmed = query.left(64);
    QStringList tokens;

    for (const QChar &ch : trimmed) {
        if (ch == QLatin1Char('\r') || ch == QLatin1Char('\n')) {
            continue;
        }
        tokens << QRegularExpression::escape(QString(ch));
    }

    if (tokens.isEmpty()) {
        return QString();
    }

    return tokens.join(QStringLiteral(R"([^\r\n]*?)"));
}
