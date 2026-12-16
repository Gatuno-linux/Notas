#pragma once
#include <QFileSystemWatcher>
#include <QFontDatabase>
#include <QSettings>
#include <QStandardPaths>
#include <QTimer>
#include <QColor>

class NoctaliaPalette : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString colors READ colors NOTIFY changed)
    Q_PROPERTY(QString fontFamily READ fontFamily CONSTANT)
    Q_PROPERTY(QString shell READ empty CONSTANT)
    Q_PROPERTY(QString userShell READ empty CONSTANT)
public:
    explicit NoctaliaPalette(const QString &dir = QStandardPaths::writableLocation(
            QStandardPaths::GenericConfigLocation) + "/luciole") : path(dir + "/colors.toml") {
        // Noctalia can replace the file atomically. Watch the directory as well.
        watch.addPath(dir);
        debounce.setSingleShot(true);
        connect(&watch, &QFileSystemWatcher::directoryChanged, this, [this]{ debounce.start(80); });
        connect(&watch, &QFileSystemWatcher::fileChanged, this, [this]{ debounce.start(80); });
        connect(&debounce, &QTimer::timeout, this, &NoctaliaPalette::reload);
        reload();
    }
    QString colors() const { return current; }
    QString empty() const { return {}; }
    QString fontFamily() const { return QFontDatabase::systemFont(QFontDatabase::FixedFont).family(); }
signals:
    void changed();
private:
    void reload() {
        if (!watch.files().contains(path)) watch.addPath(path);
        // The generated [colors] section contains simple quoted hex strings.
        QSettings file(path, QSettings::IniFormat);
        file.sync();
        file.beginGroup("colors");
        const QMap<QString,QString> keys{{"background","surface"},{"foreground","on_surface"},
            {"accent","primary"},{"red","error"},{"muted","on_surface_variant"}};
        QString next;
        for (auto it = keys.begin(); it != keys.end(); ++it) {
            const QColor value(file.value(it.value()).toString());
            if (!value.isValid()) return;
            next += it.key() + "=" + value.name() + "\n";
        }
        if (next == current) return;
        current = next;
        emit changed();
    }
    QString path, current;
    QFileSystemWatcher watch;
    QTimer debounce;
};
