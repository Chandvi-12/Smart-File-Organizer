#pragma once
#include <QMainWindow>
#include <QPushButton>
#include <QTextEdit>
#include <QProgressBar>
#include <QLabel>
#include "fileorganizer.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void selectFolder();
    void startOrganization();
    void startDuplicateScan();
    void startOrganizeSize();
    void startCleanEmpty();
    void appendLog(const QString &message);
    void updateProgress(int value, int maximum);

private:
    QString selectedFolder;
    FileOrganizer *organizer;
    
    // UI Elements
    QLabel *folderLabel;
    QPushButton *btnSelect;
    QPushButton *btnOrganize;
    QPushButton *btnDuplicates;
    QPushButton *btnOrganizeSize;
    QPushButton *btnCleanEmpty;
    QTextEdit *logArea;
    QProgressBar *progressBar;
    
    void setupUI();
};
