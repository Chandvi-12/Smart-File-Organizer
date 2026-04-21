#pragma once
#include <QString>
#include <QObject>

class FileOrganizer : public QObject {
    Q_OBJECT
public:
    explicit FileOrganizer(QObject *parent = nullptr);
    
    // Directory utilities
    void organizeDirectory(const QString &folderPath);
    void findDuplicates(const QString &folderPath);
    void organizeBySize(const QString &folderPath);
    void cleanEmptyDirectories(const QString &folderPath);

signals:
    void logMessage(const QString &message);
    void progressUpdated(int value, int maximum);
    void finished();

private:
    QString getCategoryFolder(const QString &fileName);
};
