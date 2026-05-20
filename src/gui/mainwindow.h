#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>
#include <QLabel>
#include <QFrame>
#include <QTableWidget>
#include <QLineEdit>

#include <vector>
#include <memory>

#include "../services/StudentManager.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);

private:
    QWidget *centralWidget;
    QVBoxLayout *mainLayout;
    QHBoxLayout *buttonLayout;
    QHBoxLayout *searchLayout;
    QHBoxLayout *statsLayout;

    QLabel *titleLabel;
    QLabel *subtitleLabel;
    QLabel *totalLabel;
    QLabel *avgLabel;
    QLabel *licenceLabel;
    QLabel *masterLabel;
    QLabel *phdLabel;

    QPushButton *addButton;
    QPushButton *showButton;
    QPushButton *deleteButton;
    QPushButton *modifyButton;
    QPushButton *searchButton;
    QPushButton *sortNameButton;
    QPushButton *sortGpaButton;
    QPushButton *exportCsvButton;

    QLineEdit *searchEdit;
    QTableWidget *tableWidget;
    QFrame *card;

    StudentManager manager;

    void addStudent();
    void showStudents();
    void deleteStudent();
    void modifyStudent();
    void modifyStudentById(int currentId);
    void searchStudents();
    void sortByName();
    void sortByGpa();
    void exportCsv();
    void updateStats();
    void fillTable(const std::vector<std::shared_ptr<Student>>& students);

private slots:
    void onTableDoubleClicked(int row, int column);
};

#endif