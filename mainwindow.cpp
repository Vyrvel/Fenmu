#include "mainwindow.hpp"
#include "ui_mainwindow.h"
#include "packagemanager.hpp"
#include <iostream>

<<<<<<< HEAD
MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow) { ui->setupUi(this); }
=======
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
	if (PackageManager::UpdateSyncedDatabases() == 0) {
		std::cout << "Synced database" << std::endl;
	}
}
>>>>>>> 1b0e11b7f36d0ddd0af2cd2e819ead90055db15e

MainWindow::~MainWindow() { delete ui; }
