#include "mainwindow.hpp"
#include "ui_mainwindow.h"
#include "version.hpp"

#include "packagemanager.hpp"

#include <iostream>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::MainWindow) {
	ui->setupUi(this);
	ui->statusbar->showMessage(QString("%1_%2-%3").arg(VERSION_STRING).arg(BUILD_TYPE).arg(GIT_COMMIT));
	if (PackageManager::UpdateSyncedDatabases() == 0) {
		std::cout << "Synced database" << std::endl;
	}
}

MainWindow::~MainWindow() { delete ui; }
