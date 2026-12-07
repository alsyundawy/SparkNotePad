#include "SpellCheckerFactory.h"

#include "HunspellRuntimeChecker.h"
#include "NullSpellChecker.h"

#ifdef Q_OS_MACOS
#include "MacSpellChecker.h"
#endif

#include <QCoreApplication>

namespace {
std::unique_ptr<ISpellChecker> &sharedHolder() {
    static std::unique_ptr<ISpellChecker> instance;
    return instance;
}

void cleanupSharedSpellChecker() {
    sharedHolder().reset();
}
}  // namespace

std::unique_ptr<ISpellChecker> createPlatformSpellChecker() {
#ifdef Q_OS_MACOS
    auto macChecker = std::make_unique<MacSpellChecker>();
    if (macChecker->isAvailable()) {
        return macChecker;
    }
#elif defined(Q_OS_UNIX)
    auto hunspellChecker = std::make_unique<HunspellRuntimeChecker>();
    if (hunspellChecker->isAvailable()) {
        return hunspellChecker;
    }
#endif
    return std::make_unique<NullSpellChecker>();
}

ISpellChecker *sharedPlatformSpellChecker() {
    if (QCoreApplication::closingDown()) {
        return nullptr;
    }
    auto &holder = sharedHolder();
    if (!holder) {
        holder = createPlatformSpellChecker();
        qAddPostRoutine(cleanupSharedSpellChecker);
    }
    return holder.get();
}
