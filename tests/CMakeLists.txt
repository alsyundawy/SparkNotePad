cmake_minimum_required(VERSION 3.16)

find_package(Qt6 REQUIRED COMPONENTS Core Test Widgets PrintSupport Network Svg)

set(TEST_HEADERS
    test_base64.h
    test_number_converter.h
    test_guid_timestamp.h
    test_case_converter.h
    test_math_evaluator.h
    test_crypto_manager.h
    test_code_compress_pretty.h
    test_lua_security.h
    TestLuaSandbox.h
    test_mime_tools.h
    test_toolbar_icon_manager.h
    test_closed_tabs_manager.h
    test_tab_color_manager.h
    test_autosave_recovery_manager.h
    test_extended_search_parser.h
    test_language_lexer_coverage.h
    test_document_export_manager.h
    test_markdown_preview_enhancer.h
    test_developer_tools_engine.h
    test_corresponding_file_switcher.h
    test_editorconfig_parser.h
    test_clipboard_history_dock.h
    test_quick_switcher.h
    test_v147_features.h
    test_style_migration.h
    test_substyles_keywords.h
    test_invariants_v155.h
    test_lexer_matrix.h
    test_external_tool_security.h
    test_local_mcp_server.h
    test_encoding_seam_diff.h
    test_tail_monitoring.h
    test_find_in_files.h
    test_python_macro_async.h
    test_spell_checker.h
    test_core_modules_coverage.h
    ${CMAKE_SOURCE_DIR}/src/decorators/EditorDecorator.h
    ${CMAKE_SOURCE_DIR}/src/decorators/URLFinder.h
)

set(TEST_SOURCES
    test_main.cpp
    ${CMAKE_SOURCE_DIR}/src/resources.qrc
    ${CMAKE_SOURCE_DIR}/src/toolbar_icons.qrc
    ${CMAKE_SOURCE_DIR}/src/scripts.qrc
    ${CMAKE_SOURCE_DIR}/src/features/ToolbarIconManager.cpp
    ${CMAKE_SOURCE_DIR}/src/features/ClosedTabsManager.cpp
    ${CMAKE_SOURCE_DIR}/src/features/TabColorManager.cpp
    ${CMAKE_SOURCE_DIR}/src/features/AutosaveRecoveryManager.cpp
    ${CMAKE_SOURCE_DIR}/src/features/TailMonitoringManager.cpp
    ${CMAKE_SOURCE_DIR}/src/features/FindInFilesEngine.cpp
    ${CMAKE_SOURCE_DIR}/src/docks/SearchResultsDock.cpp
    ${CMAKE_SOURCE_DIR}/src/SearchResultHighlighterDelegate.cpp
    ${CMAKE_SOURCE_DIR}/src/features/DocumentExportManager.cpp
    ${CMAKE_SOURCE_DIR}/src/features/DeveloperToolsEngine.cpp
    ${CMAKE_SOURCE_DIR}/src/features/CorrespondingFileSwitcher.cpp
    ${CMAKE_SOURCE_DIR}/src/features/EditorConfigParser.cpp
    ${CMAKE_SOURCE_DIR}/src/features/CharacterInfo.cpp
    ${CMAKE_SOURCE_DIR}/src/features/LexerStyleHelper.cpp
    ${CMAKE_SOURCE_DIR}/src/docks/ClipboardHistoryDock.cpp
    ${CMAKE_SOURCE_DIR}/src/docks/CharacterInfoDock.cpp
    ${CMAKE_SOURCE_DIR}/src/docks/DocumentMinimapDock.cpp
    ${CMAKE_SOURCE_DIR}/src/dialogs/QuickSwitcherDialog.cpp
    ${CMAKE_SOURCE_DIR}/src/utils/ExtendedSearchParser.cpp
    ${CMAKE_SOURCE_DIR}/src/utils/MarkdownPreviewEnhancer.cpp
    ${CMAKE_SOURCE_DIR}/src/utils/MarkdownThemeManager.cpp
    ${CMAKE_SOURCE_DIR}/src/ApplicationSettings.cpp
    ${CMAKE_SOURCE_DIR}/src/utils/Base64Utils.cpp
    ${CMAKE_SOURCE_DIR}/src/utils/MimeTools.cpp
    ${CMAKE_SOURCE_DIR}/src/utils/NumberConverter.cpp
    ${CMAKE_SOURCE_DIR}/src/utils/GuidTimestampUtils.cpp
    ${CMAKE_SOURCE_DIR}/src/utils/CaseConverter.cpp
    ${CMAKE_SOURCE_DIR}/src/utils/MathEvaluator.cpp
    ${CMAKE_SOURCE_DIR}/src/utils/CryptoManager.cpp
    ${CMAKE_SOURCE_DIR}/src/utils/CodeCompressPretty.cpp
    ${CMAKE_SOURCE_DIR}/src/SparkTransferManager.cpp
    ${CMAKE_SOURCE_DIR}/src/PosixFileInspector.cpp
    ${CMAKE_SOURCE_DIR}/src/utils/EncodingDetector.cpp
    ${CMAKE_SOURCE_DIR}/src/utils/FileTimeUtils.cpp
    ${CMAKE_SOURCE_DIR}/src/utils/ConfigIntegrityGuard.cpp
    ${CMAKE_SOURCE_DIR}/src/utils/ExternalToolManager.cpp
    ${CMAKE_SOURCE_DIR}/src/utils/NetworkSecurityPolicy.cpp
    ${CMAKE_SOURCE_DIR}/src/utils/RegexSafetyEngine.cpp
    ${CMAKE_SOURCE_DIR}/src/utils/MyersDiffEngine.cpp
    ${CMAKE_SOURCE_DIR}/src/widgets/MarkdownBrowser.cpp
    ${CMAKE_SOURCE_DIR}/src/features/LocalMcpServer.cpp
    ${CMAKE_SOURCE_DIR}/src/features/PythonScriptEngine.cpp
    ${CMAKE_SOURCE_DIR}/src/Macro.cpp
    ${CMAKE_SOURCE_DIR}/src/MacroStep.cpp
    ${CMAKE_SOURCE_DIR}/src/decorators/EditorDecorator.cpp
    ${CMAKE_SOURCE_DIR}/src/decorators/URLFinder.cpp
    ${CMAKE_SOURCE_DIR}/src/features/UrlUtils.cpp
    ${CMAKE_SOURCE_DIR}/src/RecentFilesListManager.cpp
    ${CMAKE_SOURCE_DIR}/src/Sorter.cpp
    ${CMAKE_SOURCE_DIR}/src/ScintillaSorter.cpp
    ${CMAKE_SOURCE_DIR}/src/utils/HashIntegrityManager.cpp
    ${CMAKE_SOURCE_DIR}/src/utils/NetworkSecurityPolicy.cpp
    ${CMAKE_SOURCE_DIR}/src/features/spell/NullSpellChecker.cpp
    ${CMAKE_SOURCE_DIR}/src/features/spell/HunspellRuntimeChecker.cpp
    ${CMAKE_SOURCE_DIR}/src/features/spell/SpellCheckDecorator.cpp
    ${CMAKE_SOURCE_DIR}/src/features/spell/SpellCheckerFactory.cpp
    ${CMAKE_SOURCE_DIR}/src/Finder.cpp
    ${CMAKE_SOURCE_DIR}/src/RangeAllocator.cpp
    ${CMAKE_SOURCE_DIR}/src/UndoAction.cpp
    ${CMAKE_SOURCE_DIR}/src/ScintillaCommenter.cpp
    ${CMAKE_SOURCE_DIR}/src/SelectionTracker.cpp
    ${CMAKE_SOURCE_DIR}/src/ScintillaNext.cpp
    ${CMAKE_SOURCE_DIR}/src/QRegexSearch.cpp
    ${CMAKE_SOURCE_DIR}/src/IFaceTable.cpp
    ${CMAKE_SOURCE_DIR}/src/IFaceTableMixer.cpp
    ${CMAKE_SOURCE_DIR}/src/SciIFaceTable.cpp
    ${CMAKE_SOURCE_DIR}/src/LuaExtension.cpp
    ${CMAKE_SOURCE_DIR}/src/LuaState.cpp
    TestLuaSandbox.cpp
)

add_executable(SparkNotePadTests ${TEST_SOURCES} ${TEST_HEADERS})

target_compile_definitions(SparkNotePadTests PRIVATE
    UNIT_TESTING=1
    SNP_SOURCE_DIR="${CMAKE_SOURCE_DIR}"
)

target_include_directories(SparkNotePadTests PRIVATE
    ${CMAKE_BINARY_DIR}/generated
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/src/utils
    ${CMAKE_SOURCE_DIR}/src/features
    ${CMAKE_SOURCE_DIR}/src/decorators
    ${CMAKE_SOURCE_DIR}/src/docks
    ${CMAKE_SOURCE_DIR}/src/widgets
    ${CMAKE_SOURCE_DIR}/thirdparty/lua/src
    ${CMAKE_SOURCE_DIR}/thirdparty/uchardet/src
    ${CMAKE_SOURCE_DIR}/thirdparty/scintilla/include
    ${CMAKE_SOURCE_DIR}/thirdparty/scintilla/qt/ScintillaEdit
    ${CMAKE_SOURCE_DIR}/thirdparty/scintilla/qt/ScintillaEditBase
    ${CMAKE_SOURCE_DIR}/thirdparty/lexilla/include
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${OPENSSL_INCLUDE_DIR}
)

target_link_libraries(SparkNotePadTests PRIVATE
    Qt6::Core
    Qt6::Test
    Qt6::Widgets
    Qt6::PrintSupport
    Qt6::Network
    Qt6::Svg
    lua
    uchardet
    scintilla
    lexilla
    ${SPARK_OPENSSL_CRYPTO}
)

if(SNP_USE_SIMDUTF AND TARGET simdutf)
    target_link_libraries(SparkNotePadTests PRIVATE simdutf)
    set_source_files_properties(${CMAKE_SOURCE_DIR}/src/utils/EncodingDetector.cpp
                                PROPERTIES COMPILE_DEFINITIONS SNP_USE_SIMDUTF=1)
    set_source_files_properties(test_main.cpp PROPERTIES COMPILE_DEFINITIONS SNP_USE_SIMDUTF=1)
endif()

if(APPLE)
    target_sources(SparkNotePadTests PRIVATE
        ${CMAKE_SOURCE_DIR}/src/features/spell/MacSpellChecker.mm
    )
    target_link_directories(SparkNotePadTests PRIVATE "${CMAKE_BINARY_DIR}/dummy_frameworks")
    target_link_libraries(SparkNotePadTests PRIVATE "-framework Security" "-framework WebKit" "-framework AppKit")
endif()

snp_apply_project_warnings(SparkNotePadTests)

add_test(NAME SparkNotePadUnitTests COMMAND SparkNotePadTests)
