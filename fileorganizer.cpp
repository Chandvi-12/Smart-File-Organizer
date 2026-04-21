#include "fileorganizer.h"
#include <QDir>
#include <QFileInfo>
#include <QFileInfoList>
#include <QCryptographicHash>
#include <QFile>
#include <QMap>
#include <QDirIterator>
#include <QCoreApplication>
#include <QDebug>

FileOrganizer::FileOrganizer(QObject *parent) : QObject(parent) {}

QString FileOrganizer::getCategoryFolder(const QString &fileName) {
    QString ext = QFileInfo(fileName).suffix().toLower();
    
    if (ext == "jpg" || ext == "jpeg" || ext == "png" || ext == "gif" || ext == "bmp") return "image";
    if (ext == "pdf" || ext == "doc" || ext == "docx" || ext == "txt" || ext == "ppt" || ext == "pptx" || ext == "xls" || ext == "xlsx") return "doc";
    if (ext == "mp4" || ext == "mkv" || ext == "avi" || ext == "mov") return "video";
    
    return "other";
}

void FileOrganizer::organizeDirectory(const QString &folderPath) {
    QDir dir(folderPath);
    if (!dir.exists()) {
        emit logMessage("Error: Directory does not exist.");
        emit finished();
        return;
    }

    dir.setFilter(QDir::Files | QDir::NoDotAndDotDot);
    QFileInfoList fileList = dir.entryInfoList();
    
    int total = fileList.size();
    int current = 0;
    
    emit logMessage("Starting organization in: " + folderPath);
    
    for (const QFileInfo &fileInfo : fileList) {
        // Keep the UI responsive
        QCoreApplication::processEvents();
        
        QString category = getCategoryFolder(fileInfo.fileName());
        QDir categoryDir(dir.absoluteFilePath(category));
        
        if (!categoryDir.exists()) {
            dir.mkdir(category);
            emit logMessage("Created folder: " + category);
        }
        
        QString oldPath = fileInfo.absoluteFilePath();
        QString newPath = categoryDir.absoluteFilePath(fileInfo.fileName());
        
        // Handle logic if file already exists in new directory
        if (QFileInfo::exists(newPath)) {
             emit logMessage("Skipped (Already exists): " + fileInfo.fileName());
        }
        else if (QFile::rename(oldPath, newPath)) {
            emit logMessage("Moved: " + fileInfo.fileName() + " -> " + category);
        } else {
            emit logMessage("Failed to move: " + fileInfo.fileName());
        }
        
        current++;
        emit progressUpdated(current, total);
    }
    
    emit logMessage("Organization complete!");
    emit progressUpdated(100, 100);
    emit finished();
}

void FileOrganizer::findDuplicates(const QString &folderPath) {
    QDir dir(folderPath);
    if (!dir.exists()) {
        emit logMessage("Error: Directory does not exist.");
        emit finished();
        return;
    }
    
    emit logMessage("Scanning for duplicates in: " + folderPath);

    QDirIterator it(folderPath, QDir::Files | QDir::NoDotAndDotDot, QDirIterator::Subdirectories);
    
    QMap<QByteArray, QString> fileHashes;
    int movedCount = 0;
    
    QString dupFolderPath = dir.absoluteFilePath("Duplicates");
    
    // Check total files first for progress bar (this might take a second for large directories)
    // For simplicity, we just use a determinate/indeterminate progress
    emit progressUpdated(0, 0); // indeterminate
    
    while (it.hasNext()) {
        QCoreApplication::processEvents();
        
        QString filePath = it.next();
        QFileInfo fileInfo(filePath);
        
        // Skip the duplicates folder to avoid recursive hashing
        if (filePath.contains("/Duplicates/") || filePath.contains("\\Duplicates\\")) {
            continue; 
        }
        
        QFile file(filePath);
        if (file.open(QFile::ReadOnly)) {
            QCryptographicHash hash(QCryptographicHash::Sha256);
            if (hash.addData(&file)) {
                QByteArray fileHash = hash.result();
                
                if (fileHashes.contains(fileHash)) {
                    // Duplicate found!
                    emit logMessage("Duplicate found: " + fileInfo.fileName());
                    
                    QDir dupDir(dupFolderPath);
                    if (!dupDir.exists()) {
                        dir.mkdir("Duplicates");
                    }
                    
                    QString newPath = dupDir.absoluteFilePath(fileInfo.fileName());
                    
                    // Handle name conflict in Duplicates folder
                    int counter = 1;
                    QFileInfo newFileInfo(newPath);
                    while (newFileInfo.exists()) {
                        newPath = dupDir.absoluteFilePath(fileInfo.baseName() + "_" + QString::number(counter) + "." + fileInfo.suffix());
                        newFileInfo.setFile(newPath);
                        counter++;
                    }
                    
                    file.close(); // Close file handle before a rename move operation
                    if (QFile::rename(filePath, newPath)) {
                        emit logMessage("Moved duplicate to: " + newPath);
                        movedCount++;
                    } else {
                        emit logMessage("Failed to move duplicate: " + filePath);
                    }
                } else {
                    fileHashes.insert(fileHash, filePath);
                }
            }
            file.close();
        }
    }
    
    emit logMessage(QString("Duplicate scan complete! safely moved %1 duplicate(s) to Duplicates folder.").arg(movedCount));
    emit progressUpdated(100, 100);
    emit finished();
}

void FileOrganizer::organizeBySize(const QString &folderPath) {
    QDir dir(folderPath);
    if (!dir.exists()) {
        emit logMessage("Error: Directory does not exist.");
        emit finished();
        return;
    }

    dir.setFilter(QDir::Files | QDir::NoDotAndDotDot);
    QFileInfoList fileList = dir.entryInfoList();
    
    int total = fileList.size();
    int current = 0;
    
    emit logMessage("Starting organization by Size in: " + folderPath);
    
    QString sizeTiny = "Size - Tiny";
    QString sizeMedium = "Size - Medium";
    QString sizeMassive = "Size - Massive";
    
    for (const QFileInfo &fileInfo : fileList) {
        QCoreApplication::processEvents();
        
        qint64 sizeBytes = fileInfo.size();
        QString category;
        
        // < 1MB
        if (sizeBytes < 1024 * 1024) {
            category = sizeTiny;
        } 
        // > 100MB
        else if (sizeBytes > 100LL * 1024LL * 1024LL) {
            category = sizeMassive;
        } 
        // 1MB - 100MB
        else {
            category = sizeMedium;
        }
        
        QDir categoryDir(dir.absoluteFilePath(category));
        
        if (!categoryDir.exists()) {
            dir.mkdir(category);
            emit logMessage("Created folder: " + category);
        }
        
        QString oldPath = fileInfo.absoluteFilePath();
        QString newPath = categoryDir.absoluteFilePath(fileInfo.fileName());
        
        if (QFileInfo::exists(newPath)) {
            emit logMessage("Skipped (Already exists): " + fileInfo.fileName());
        }
        else if (QFile::rename(oldPath, newPath)) {
            emit logMessage("Moved: " + fileInfo.fileName() + " -> " + category);
        } else {
            emit logMessage("Failed to move: " + fileInfo.fileName());
        }
        
        current++;
        emit progressUpdated(current, total);
    }
    
    emit logMessage("Size Organization complete!");
    emit progressUpdated(100, 100);
    emit finished();
}

void FileOrganizer::cleanEmptyDirectories(const QString &folderPath) {
    QDir dir(folderPath);
    if (!dir.exists()) {
        emit logMessage("Error: Directory does not exist.");
        emit finished();
        return;
    }
    
    emit logMessage("Scanning for empty directories in: " + folderPath);
    emit progressUpdated(0, 0); // indeterminate progress
    
    int removedCount = 0;
    
    // We need to delete from innermost outward, so basic Subdirectories iterator won't be perfectly optimal if we do it in one pass.
    // However, a simple repeated pass or post-order traversal works.
    // Let's do a bottom-up post-order by storing them in a list and sorting by depth (string length descending).
    QDirIterator it(folderPath, QDir::Dirs | QDir::NoDotAndDotDot, QDirIterator::Subdirectories);
    QStringList dirList;
    while (it.hasNext()) {
        dirList.append(it.next());
    }
    
    // Sort descending by length so deeper directories are deleted first
    std::sort(dirList.begin(), dirList.end(), [](const QString& a, const QString& b) {
        return a.length() > b.length();
    });
    
    for (const QString &dirPath : dirList) {
        QCoreApplication::processEvents();
        QDir currentDir(dirPath);
        
        // Check if empty
        if (currentDir.isEmpty()) {
            if (currentDir.removeRecursively()) { // removes the empty directory
                emit logMessage("Removed empty folder: " + currentDir.dirName());
                removedCount++;
            }
        }
    }
    
    emit logMessage(QString("Cleanup complete! Removed %1 empty folder(s).").arg(removedCount));
    emit progressUpdated(100, 100);
    emit finished();
}
