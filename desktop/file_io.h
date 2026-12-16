#pragma once
#include <QCoreApplication>
#include <QObject>
#include <QProcess>
#include <QJsonDocument>
#include <QVariantMap>

class FileIo : public QObject {
    Q_OBJECT
    Q_PROPERTY(bool busy READ busy NOTIFY busyChanged)
public:
    explicit FileIo(QObject *parent = nullptr) : QObject(parent) {
        connect(&process, &QProcess::errorOccurred, this, [this](QProcess::ProcessError error) {
            if (error != QProcess::FailedToStart) return;
            active = false; emit busyChanged();
            emit completed(QVariantMap{{"ok", false}, {"error", "Falha ao iniciar o Python."}});
        });
        connect(&process, &QProcess::finished, this, [this](int code) {
            const auto result = QJsonDocument::fromJson(process.readAllStandardOutput()).toVariant().toMap();
            active = false; emit busyChanged();
            emit completed(code == 0 && !result.isEmpty() ? result : QVariantMap{{"ok", false}, {"error", "Falha no processamento do arquivo."}});
        });
    }
    bool busy() const { return active; }
    Q_INVOKABLE void request(const QVariantMap &message) {
        if (active) return;
        active = true; emit busyChanged();
        const auto helper = QCoreApplication::applicationDirPath() + "/../lib/notas/file_io.py";
        process.start("/usr/bin/python3", {"-I", helper});
        process.write(QJsonDocument::fromVariant(message).toJson(QJsonDocument::Compact) + '\n');
        process.closeWriteChannel();
    }
signals:
    void busyChanged();
    void completed(QVariant result);
private:
    QProcess process;
    bool active = false;
};
