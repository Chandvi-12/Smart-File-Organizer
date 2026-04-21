#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>
#include <QFileDialog>
#include <QMessageBox>
#include <QScrollBar>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), organizer(new FileOrganizer(this)) {
    
    setWindowTitle("Smart File Organizer");
    resize(700, 520);
    
    this->setStyleSheet(
        "QMainWindow { background-color: #1e1e2e; }"
        "QLabel { color: #cdd6f4; font-size: 13px; }"
        "QPushButton {"
        "    background-color: #89b4fa;"
        "    color: #1e1e2e;"
        "    font-weight: bold;"
        "    border-radius: 6px;"
        "    padding: 8px 16px;"
        "}"
        "QPushButton:hover { background-color: #b4befe; }"
        "QPushButton:pressed { background-color: #74c7ec; }"
        "QPushButton:disabled { background-color: #45475a; color: #a6adc8; }"
        "QProgressBar {"
        "    border: 2px solid #313244;"
        "    border-radius: 5px;"
        "    text-align: center;"
        "    color: #cdd6f4;"
        "    background-color: #181825;"
        "}"
        "QProgressBar::chunk { background-color: #a6e3a1; border-radius: 3px; }"
        "QTextEdit {"
        "    background-color: #11111b;"
        "    color: #a6adc8;"
        "    border: 1px solid #313244;"
        "    border-radius: 4px;"
        "    font-family: Consolas;"
        "}"
    );
    
    // Connections from background logic to UI logic
    connect(organizer, &FileOrganizer::logMessage, this, &MainWindow::appendLog);
    connect(organizer, &FileOrganizer::progressUpdated, this, &MainWindow::updateProgress);
    
    setupUI();
}

MainWindow::~MainWindow() {}

void MainWindow::setupUI() {
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    
    // Top Row: Select Folder
    QHBoxLayout *topLayout = new QHBoxLayout();
    btnSelect = new QPushButton("Browse Directory...", this);
    folderLabel = new QLabel("No folder selected", this);
    
    // Give some modern font/style to the label
    QFont labelFont = folderLabel->font();
    labelFont.setItalic(true);
    folderLabel->setFont(labelFont);
    folderLabel->setStyleSheet("color: #a6adc8;");
    
    topLayout->addWidget(btnSelect);
    topLayout->addWidget(folderLabel, 1);
    
    // Middle Buttons
    QHBoxLayout *actionLayout1 = new QHBoxLayout();
    btnOrganize = new QPushButton("📁 Organize by Category", this);
    btnDuplicates = new QPushButton("👯 Move Duplicates", this);
    
    QHBoxLayout *actionLayout2 = new QHBoxLayout();
    btnOrganizeSize = new QPushButton("📊 Organize By Size", this);
    btnCleanEmpty = new QPushButton("🧹 Clean Empty Folders", this);
    
    btnOrganize->setEnabled(false);
    btnDuplicates->setEnabled(false);
    btnOrganizeSize->setEnabled(false);
    btnCleanEmpty->setEnabled(false);
    
    // Increase button size slightly
    btnOrganize->setMinimumHeight(40);
    btnDuplicates->setMinimumHeight(40);
    btnOrganizeSize->setMinimumHeight(40);
    btnCleanEmpty->setMinimumHeight(40);
    
    actionLayout1->addWidget(btnOrganize);
    actionLayout1->addWidget(btnDuplicates);
    actionLayout2->addWidget(btnOrganizeSize);
    actionLayout2->addWidget(btnCleanEmpty);
    
    // Progress and Logs
    progressBar = new QProgressBar(this);
    progressBar->setValue(0);
    progressBar->setTextVisible(true);
    
    logArea = new QTextEdit(this);
    logArea->setReadOnly(true);
    
    // Add to main layout
    mainLayout->addLayout(topLayout);
    mainLayout->addSpacing(15);
    mainLayout->addLayout(actionLayout1);
    mainLayout->addLayout(actionLayout2);
    mainLayout->addSpacing(15);
    mainLayout->addWidget(progressBar);
    mainLayout->addWidget(logArea);
    
    // Action connections
    connect(btnSelect, &QPushButton::clicked, this, &MainWindow::selectFolder);
    connect(btnOrganize, &QPushButton::clicked, this, &MainWindow::startOrganization);
    connect(btnDuplicates, &QPushButton::clicked, this, &MainWindow::startDuplicateScan);
    connect(btnOrganizeSize, &QPushButton::clicked, this, &MainWindow::startOrganizeSize);
    connect(btnCleanEmpty, &QPushButton::clicked, this, &MainWindow::startCleanEmpty);
}

void MainWindow::selectFolder() {
    QString dir = QFileDialog::getExistingDirectory(this, "Select Directory to Organize",
                                                    QString(), QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks);
    
    if (!dir.isEmpty()) {
        selectedFolder = dir;
        folderLabel->setText(dir);
        folderLabel->setStyleSheet("color: #a6e3a1; font-weight: bold;"); // Reset color on valid pick
        
        btnOrganize->setEnabled(true);
        btnDuplicates->setEnabled(true);
        btnOrganizeSize->setEnabled(true);
        btnCleanEmpty->setEnabled(true);
        logArea->append("[SYSTEM] Selected directory: " + dir);
    }
}

void MainWindow::startOrganization() {
    if (selectedFolder.isEmpty()) return;
    
    btnOrganize->setEnabled(false);
    btnDuplicates->setEnabled(false);
    btnOrganizeSize->setEnabled(false);
    btnCleanEmpty->setEnabled(false);
    btnSelect->setEnabled(false);
    progressBar->setValue(0);
    logArea->append("\n====================================");
    logArea->append(">>> Starting Category Organization...");
    
    organizer->organizeDirectory(selectedFolder);
    
    btnOrganize->setEnabled(true);
    btnDuplicates->setEnabled(true);
    btnOrganizeSize->setEnabled(true);
    btnCleanEmpty->setEnabled(true);
    btnSelect->setEnabled(true);
}

void MainWindow::startDuplicateScan() {
    if (selectedFolder.isEmpty()) return;
    
    btnOrganize->setEnabled(false);
    btnDuplicates->setEnabled(false);
    btnOrganizeSize->setEnabled(false);
    btnCleanEmpty->setEnabled(false);
    btnSelect->setEnabled(false);
    progressBar->setValue(0);
    logArea->append("\n====================================");
    logArea->append(">>> Starting Deep Duplicate Scan (SHA-256)...");
    
    organizer->findDuplicates(selectedFolder);
    
    btnOrganize->setEnabled(true);
    btnDuplicates->setEnabled(true);
    btnOrganizeSize->setEnabled(true);
    btnCleanEmpty->setEnabled(true);
    btnSelect->setEnabled(true);
}

void MainWindow::startOrganizeSize() {
    if (selectedFolder.isEmpty()) return;

    btnOrganize->setEnabled(false);
    btnDuplicates->setEnabled(false);
    btnOrganizeSize->setEnabled(false);
    btnCleanEmpty->setEnabled(false);
    btnSelect->setEnabled(false);
    progressBar->setValue(0);
    logArea->append("\n====================================");
    logArea->append(">>> Starting Output By Size...");

    organizer->organizeBySize(selectedFolder);

    btnOrganize->setEnabled(true);
    btnDuplicates->setEnabled(true);
    btnOrganizeSize->setEnabled(true);
    btnCleanEmpty->setEnabled(true);
    btnSelect->setEnabled(true);
}

void MainWindow::startCleanEmpty() {
    if (selectedFolder.isEmpty()) return;

    btnOrganize->setEnabled(false);
    btnDuplicates->setEnabled(false);
    btnOrganizeSize->setEnabled(false);
    btnCleanEmpty->setEnabled(false);
    btnSelect->setEnabled(false);
    progressBar->setValue(0);
    logArea->append("\n====================================");
    logArea->append(">>> Performing Cleanup of Empty Folders...");

    organizer->cleanEmptyDirectories(selectedFolder);

    btnOrganize->setEnabled(true);
    btnDuplicates->setEnabled(true);
    btnOrganizeSize->setEnabled(true);
    btnCleanEmpty->setEnabled(true);
    btnSelect->setEnabled(true);
}

void MainWindow::appendLog(const QString &message) {
    logArea->append(message);
    // Auto scroll
    logArea->verticalScrollBar()->setValue(logArea->verticalScrollBar()->maximum());
}

void MainWindow::updateProgress(int value, int maximum) {
    progressBar->setMaximum(maximum);
    progressBar->setValue(value);
}
