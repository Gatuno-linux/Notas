#include <QtTest>
#include <QQuickWindow>
#include <QQuickItem>
#include <QQuickStyle>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "file_io.h"
#include "palette.h"

class Check : public QObject {
    Q_OBJECT
private slots:
    void cleanClose_data() {
        QTest::addColumn<bool>("shortcut");
        QTest::newRow("native") << false;
        QTest::newRow("Ctrl+Q") << true;
    }
    void cleanClose() {
        QFETCH(bool, shortcut);
        NoctaliaPalette theme;
        FileIo io, tree;
        QQmlApplicationEngine engine;
        engine.addImportPath("qrc:/vendor");
        engine.rootContext()->setContextProperty("themeFiles", &theme);
        engine.setInitialProperties({{"io",QVariant::fromValue(&io)},{"treeIo",QVariant::fromValue(&tree)}});
        engine.load(QUrl("qrc:/ui/EditorBase.qml"));
        QVERIFY(!engine.rootObjects().isEmpty());
        auto root = engine.rootObjects().first();
        auto window = root->findChild<QQuickWindow *>();
        QVERIFY(window);
        QVERIFY(QMetaObject::invokeMethod(root,"showEditor",Q_ARG(QVariant,QVariant("{}"))));
        QVERIFY(QTest::qWaitForWindowExposed(window));
        QSignalSpy done(window,SIGNAL(finished()));
        if (shortcut) {
            QVERIFY(QTest::qWaitForWindowActive(window));
            QTest::keyClick(window, Qt::Key_Q, Qt::ControlModifier);
        } else {
            QVERIFY(window->close());
        }
        QTRY_COMPARE(done.count(),1);
        QVERIFY(!window->isVisible());
    }
    void editor_data() {
        QTest::addColumn<QString>("choice");
        QTest::newRow("save") << QString("save");
        QTest::newRow("discard") << QString("discard");
    }
    void editor() {
        QFETCH(QString, choice);
        QTemporaryDir tmp;
        QVERIFY(tmp.isValid());
        const auto path = tmp.filePath("colors.toml");
        auto write = [&](QByteArray color) {
            QSaveFile file(path);
            QVERIFY(file.open(QIODevice::WriteOnly));
            file.write("[colors]\nsurface = \""+color+"\"\non_surface = \"#012345\"\nprimary = \"#aa9911\"\nerror = \"#990022\"\non_surface_variant = \"#777777\"\n[light]\nsurface = \"#000000\"\n");
            QVERIFY(file.commit());
        };
        write("#15162e");
        NoctaliaPalette theme(tmp.path());
        FileIo io, tree;
        QQmlApplicationEngine engine;
        engine.addImportPath("qrc:/vendor");
        engine.rootContext()->setContextProperty("themeFiles", &theme);
        engine.setInitialProperties({{"io",QVariant::fromValue(&io)},{"treeIo",QVariant::fromValue(&tree)}});
        engine.load(QUrl("qrc:/ui/EditorBase.qml"));
        QVERIFY(!engine.rootObjects().isEmpty());
        auto root = engine.rootObjects().first();
        auto window = root->findChild<QQuickWindow *>();
        QVERIFY(window);
        QCOMPARE(window->title(), QString("Notas"));
        QFile doc(tmp.filePath("Ação #1.txt"));
        QVERIFY(doc.open(QIODevice::WriteOnly));
        doc.write("Teste"); doc.close();
        const QVariant data = QString::fromUtf8(QJsonDocument(QJsonObject{{"fileUrl",QUrl::fromLocalFile(doc.fileName()).toString(QUrl::FullyEncoded)}}).toJson());
        QVERIFY(QMetaObject::invokeMethod(root,"showEditor",Q_ARG(QVariant,data)));
        auto editor = window->findChild<QQuickItem *>("editor");
        QVERIFY(editor);
        QTRY_COMPARE(editor->property("text").toString(), "Teste");
        QCOMPARE(window->color(),QColor("#15162e"));
        QVERIFY(QTest::qWaitForWindowExposed(window));
        editor->forceActiveFocus();
        QVERIFY(editor->hasActiveFocus());
        QTest::keyClick(window,Qt::Key_End);
        QTest::keyClick(window,'x');
        QTRY_COMPARE(editor->property("text").toString(), "Testex");
        write("#fafafa");
        QTRY_COMPARE(window->color(), QColor("#fafafa"));
        write("#141522");
        QTRY_COMPARE(window->color(), QColor("#141522"));
        QCOMPARE(editor->property("text").toString(), "Testex");
        QSignalSpy done(window,SIGNAL(finished()));
        QVERIFY(!window->close());
        auto dialog = window->findChild<QObject *>("unsavedDialog");
        QVERIFY(dialog);
        QTRY_VERIFY(dialog->property("visible").toBool());
        QVERIFY(QMetaObject::invokeMethod(dialog,"choose",Q_ARG(QVariant,QVariant("cancel"))));
        QTRY_VERIFY(!dialog->property("visible").toBool());
        QVERIFY(window->isVisible());
        QCOMPARE(done.count(),0);
        QCOMPARE(editor->property("text").toString(), "Testex");
        QVERIFY(!window->close());
        QTRY_VERIFY(dialog->property("visible").toBool());
        QVERIFY(QMetaObject::invokeMethod(dialog,"choose",Q_ARG(QVariant,QVariant(choice))));
        QTRY_COMPARE(done.count(),1);
        QTRY_VERIFY(!window->isVisible());
        QVERIFY(doc.open(QIODevice::ReadOnly));
        QCOMPARE(doc.readAll(),choice == "save" ? QByteArray("Testex") : QByteArray("Teste"));
    }
};
int main(int argc,char **argv) {
    QTemporaryDir config;
    if (!config.isValid()) return 1;
    qputenv("XDG_CONFIG_HOME",config.path().toUtf8());
    QGuiApplication app(argc,argv);
    QQuickStyle::setStyle("Basic");
    Check test;
    return QTest::qExec(&test,argc,argv);
}
#include "check.moc"
