#include "MacSpellChecker.h"

#import <AppKit/AppKit.h>

#include <QCoreApplication>
#include <QThread>

namespace {
bool isOnMainQtThread() {
    const QCoreApplication *app = QCoreApplication::instance();
    return (app == nullptr) || (QThread::currentThread() == app->thread());
}
}  // namespace

MacSpellChecker::MacSpellChecker() {
    Q_ASSERT(isOnMainQtThread());
    if (!isOnMainQtThread()) {
        return;
    }
    @autoreleasepool {
        if ([NSSpellChecker sharedSpellChecker] != nil) {
            m_spellTag = static_cast<std::intptr_t>([NSSpellChecker uniqueSpellDocumentTag]);
            m_hasTag = true;
        }
    }
}

MacSpellChecker::~MacSpellChecker() {
    if (!m_hasTag || !isOnMainQtThread()) {
        return;
    }
    @autoreleasepool {
        NSSpellChecker *checker = [NSSpellChecker sharedSpellChecker];
        if (checker != nil) {
            [checker closeSpellDocumentWithTag:static_cast<NSInteger>(m_spellTag)];
        }
    }
}

bool MacSpellChecker::isAvailable() const {
    if (!isOnMainQtThread()) {
        return false;
    }
    @autoreleasepool {
        return [NSSpellChecker sharedSpellChecker] != nil;
    }
}

QString MacSpellChecker::backendName() const {
    return QStringLiteral("macOS Native NSSpellChecker");
}

bool MacSpellChecker::isCorrect(const QString &word) const {
    Q_ASSERT(isOnMainQtThread());
    if (word.trimmed().isEmpty() || !isOnMainQtThread()) {
        return true;
    }
    @autoreleasepool {
        NSSpellChecker *checker = [NSSpellChecker sharedSpellChecker];
        if (checker == nil) {
            return true;
        }
        NSString *nsWord = word.toNSString();
        const NSRange misspelled = [checker checkSpellingOfString:nsWord
                                                       startingAt:0
                                                         language:nil
                                                             wrap:NO
                                           inSpellDocumentWithTag:static_cast<NSInteger>(m_spellTag)
                                                        wordCount:nullptr];
        return misspelled.location == NSNotFound;
    }
}

QStringList MacSpellChecker::suggestions(const QString &word, int maxSuggestions) const {
    Q_ASSERT(isOnMainQtThread());
    QStringList out;
    if (word.trimmed().isEmpty() || maxSuggestions <= 0 || !isOnMainQtThread()) {
        return out;
    }
    @autoreleasepool {
        NSSpellChecker *checker = [NSSpellChecker sharedSpellChecker];
        if (checker == nil) {
            return out;
        }
        NSString *nsWord = word.toNSString();
        NSArray<NSString *> *guesses =
            [checker guessesForWordRange:NSMakeRange(0, nsWord.length)
                                inString:nsWord
                                language:nil
                  inSpellDocumentWithTag:static_cast<NSInteger>(m_spellTag)];
        for (NSString *guess in guesses) {
            if (out.size() >= maxSuggestions) {
                break;
            }
            out.append(QString::fromNSString(guess));
        }
    }
    return out;
}

bool MacSpellChecker::addToPersonalDictionary(const QString &word) {
    Q_ASSERT(isOnMainQtThread());
    if (word.trimmed().isEmpty() || !isOnMainQtThread()) {
        return false;
    }
    @autoreleasepool {
        NSSpellChecker *checker = [NSSpellChecker sharedSpellChecker];
        if (checker == nil) {
            return false;
        }
        [checker learnWord:word.toNSString()];
        return true;
    }
}

bool MacSpellChecker::ignoreWord(const QString &word) {
    Q_ASSERT(isOnMainQtThread());
    if (word.trimmed().isEmpty() || !isOnMainQtThread()) {
        return false;
    }
    @autoreleasepool {
        NSSpellChecker *checker = [NSSpellChecker sharedSpellChecker];
        if (checker == nil) {
            return false;
        }
        [checker ignoreWord:word.toNSString() inSpellDocumentWithTag:static_cast<NSInteger>(m_spellTag)];
        return true;
    }
}
