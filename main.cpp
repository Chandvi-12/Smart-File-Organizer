#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    
    // Set a clean modern style for all platforms
    a.setStyle("Fusion");
    
    MainWindow w;
    w.show();
    
    return a.exec();
}
