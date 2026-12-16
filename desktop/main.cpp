#include <QGuiApplication>
#include <QQuickStyle>
#include <QQuickWindow>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QFileInfo>
#include <QJsonObject>
#include "file_io.h"
#include "palette.h"

int main(int argc, char **argv) {
    if (argc == 2 && QByteArray(argv[1]) == "--version") { puts("Notas 1.0.0"); return 0; }
    if (argc > 2) { qWarning("Uso: notas [arquivo ou pasta]"); return 2; }
    QJsonObject payload;
    if (argc == 2) {
        QFileInfo input(QFile::decodeName(argv[1]));
        payload.insert(input.isDir() ? "folderUrl" : "fileUrl",
                       QUrl::fromLocalFile(input.absoluteFilePath()).toString(QUrl::FullyEncoded));
    }
    int count = 1;
    QGuiApplication app(count, argv);
    app.setApplicationName("Notas");
    app.setDesktopFileName("notas");
    QQuickStyle::setStyle("Basic");
    NoctaliaPalette theme;
    FileIo io, tree;
    QQmlApplicationEngine engine;
    engine.addImportPath("qrc:/vendor");
    engine.rootContext()->setContextProperty("themeFiles", &theme);
    engine.setInitialProperties({{"io", QVariant::fromValue(&io)}, {"treeIo", QVariant::fromValue(&tree)}});
    engine.load(QUrl("qrc:/ui/EditorBase.qml"));
    if (engine.rootObjects().isEmpty()) return 1;
    auto root = engine.rootObjects().first();
    auto window = root->findChild<QQuickWindow *>();
    if (!window) return 1;
    QObject::connect(window, SIGNAL(finished()), &app, SLOT(quit()), Qt::QueuedConnection);
    const QVariant data = QString::fromUtf8(QJsonDocument(payload).toJson(QJsonDocument::Compact));
    if (!QMetaObject::invokeMethod(root, "showEditor", Q_ARG(QVariant, data))) return 1;
    return app.exec();
}
