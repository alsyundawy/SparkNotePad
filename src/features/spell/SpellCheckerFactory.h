#pragma once
/*
 * This file is part of SparkNotePad.
 * Factory resolving platform-native zero-bloat spell checker backends.
 */

#include "ISpellChecker.h"

#include <memory>

std::unique_ptr<ISpellChecker> createPlatformSpellChecker();
ISpellChecker *sharedPlatformSpellChecker();
