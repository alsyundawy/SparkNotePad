#pragma once
/*
 * SparkNotePad Macro Bounding & Non-Blocking Async Python Execution Tests (SNP-160-04)
 */

#include <QObject>
#include <QPointer>
#include <QSignalSpy>
#include <QTemporaryDir>
#include <QTest>
#include <memory>

#include "Macro.h"
#include "ScintillaNext.h"
#include "features/PythonScriptEngine.h"

class TestPythonMacroAsync : public QObject {
    Q_OBJECT

private slots:
    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testMacroReplayTillEofStopsAtIterationCapWithoutInfiniteLoop() {
        auto editor = std::make_unique<ScintillaNext>(QStringLiteral("macro_loop.txt"));
        editor->setText("01234567890123456789012345678901234567890123456789");
        editor->gotoPos(50);

        // Moving backward on a constant-length buffer satisfies `currentPos() != curPos` every step.
        // Verify replayTillEndOfFile enforces the iteration ceiling instead of looping unboundedly.
        Macro backwardStep;
        backwardStep.addMacroStep(Scintilla::Message::CharLeft, 0, 0);

        const bool completedBeforeCap = backwardStep.replayTillEndOfFile(editor.get(), 25);
        QVERIFY(!completedBeforeCap);
        QCOMPARE(editor->currentPos(), static_cast<sptr_t>(25));

        // Advancing macro finishes cleanly before reaching cap
        Macro normal;
        normal.addMacroStep(Scintilla::Message::LineEnd, 0, 0);
        const bool normalCompleted = normal.replayTillEndOfFile(editor.get(), 25);
        QVERIFY(normalCompleted);
    }

    // NOLINTNEXTLINE(readability-convert-member-functions-to-static)
    void testPythonAsyncExecutionNonBlockingAndEditorLifetimeSafe() {
        if (PythonScriptEngine::getPythonInterpreterPath().isEmpty()) {
            QSKIP("Python 3 interpreter not available on test runner");
        }

        // 1. Successful async snippet execution without blocking caller thread
        PythonScriptTask *task =
            PythonScriptEngine::startExecuteCodeAsync(QStringLiteral("print('async-ok-' + str(21 * 2))"), {}, this);
        QVERIFY(task != nullptr);
        QSignalSpy finishedSpy(task, &PythonScriptTask::finished);
        QVERIFY(finishedSpy.wait(10000));
        QCOMPARE(finishedSpy.count(), 1);
        const auto res = finishedSpy.takeFirst().at(0).value<PythonExecutionResult>();
        QVERIFY(res.success);
        QCOMPARE(res.exitCode, 0);
        QVERIFY(res.standardOutput.contains(QStringLiteral("async-ok-42")));
        task->deleteLater();

        // 2. Async cancel aborts long sleep quickly (< 3s rather than full 30s sleep)
        PythonScriptTask *slowTask =
            PythonScriptEngine::startExecuteCodeAsync(QStringLiteral("import time\ntime.sleep(30)\n"), {}, this);
        QVERIFY(slowTask != nullptr);
        QSignalSpy slowSpy(slowTask, &PythonScriptTask::finished);
        QTest::qWait(100);
        slowTask->cancel();
        QVERIFY(slowSpy.wait(5000));
        const auto cancelRes = slowSpy.takeFirst().at(0).value<PythonExecutionResult>();
        QVERIFY(!cancelRes.success);
        slowTask->deleteLater();

        // 3. Editor closed mid-execution must not crash when async task finishes
        auto tempEditor = std::make_unique<ScintillaNext>(QStringLiteral("closing.py"));
        tempEditor->setText("import time\ntime.sleep(0.2)\nprint('late-output')\n");
        const QPointer<PythonScriptTask> edTask =
            PythonScriptEngine::startExecuteInEditorAsync(tempEditor.get(), false, nullptr, 5000, this);
        QVERIFY(!edTask.isNull());
        QSignalSpy edSpy(edTask.data(), &PythonScriptTask::finished);
        tempEditor.reset();  // Simulate user closing the tab before Python returns
        QVERIFY(edSpy.wait(5000));
        QCOMPARE(edSpy.count(), 1);
        if (edTask) {
            edTask->deleteLater();
        }

        // 4. executeFile preserves both stdout and stderr in combinedOutput when exit code is non-zero
        QTemporaryDir pyDir;
        QVERIFY(pyDir.isValid());
        const QString pyFilePath = pyDir.filePath(QStringLiteral("both_streams.py"));
        {
            QFile pf(pyFilePath);
            QVERIFY(pf.open(QIODevice::WriteOnly | QIODevice::Text));
            pf.write("import sys\nprint('stdout-marker')\nprint('stderr-marker', file=sys.stderr)\nsys.exit(2)\n");
        }
        const PythonExecutionResult fileRes = PythonScriptEngine::executeFile(pyFilePath);
        QVERIFY(!fileRes.success);
        QCOMPARE(fileRes.exitCode, 2);
        QVERIFY(fileRes.combinedOutput.contains(QStringLiteral("stdout-marker")));
        QVERIFY(fileRes.combinedOutput.contains(QStringLiteral("stderr-marker")));

        // 5. startExecuteInEditorAsync must report ok=false when script exits non-zero with stderr
        auto errEditor = std::make_unique<ScintillaNext>(QStringLiteral("fail_script.py"));
        errEditor->setText("import sys\nprint('fail-stderr', file=sys.stderr)\nsys.exit(3)\n");
        bool callbackCalled = false;
        bool callbackOk = true;
        PythonScriptTask *failTask = PythonScriptEngine::startExecuteInEditorAsync(
            errEditor.get(), false,
            [&callbackCalled, &callbackOk](bool ok, const QString &) {
                callbackCalled = true;
                callbackOk = ok;
            },
            5000, this);
        QVERIFY(failTask != nullptr);
        QSignalSpy failSpy(failTask, &PythonScriptTask::finished);
        QVERIFY(failSpy.wait(5000));
        QTest::qWait(50);
        QVERIFY(callbackCalled);
        QVERIFY(!callbackOk);
        failTask->deleteLater();
    }
};
