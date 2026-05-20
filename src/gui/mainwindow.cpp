#include "mainwindow.h"

#include "../models/UndergraduateStudent.h"
#include "../models/GraduateStudent.h"
#include "../models/PhDStudent.h"
#include "../persistence/PersistenceManager.h"

#include <QInputDialog>
#include <QMessageBox>
#include <QStringList>
#include <QHeaderView>
#include <QTableWidgetItem>
#include <QFileDialog>
#include <QTextStream>
#include <QFile>
#include <QStringConverter>

#include <memory>
#include <vector>
#include <algorithm>
#include <stdexcept>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent) {
    setWindowTitle("Student Manager");
    resize(1150, 700);

    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(25, 25, 25, 25);
    mainLayout->setSpacing(18);

    titleLabel = new QLabel("Gestion des étudiants");
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setObjectName("titleLabel");

    subtitleLabel = new QLabel("Application de gestion des étudiants en Licence, Master et Doctorat");
    subtitleLabel->setAlignment(Qt::AlignCenter);

    card = new QFrame();
    card->setObjectName("cardFrame");

    buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(12);

    searchLayout = new QHBoxLayout();
    searchLayout->setSpacing(12);

    statsLayout = new QHBoxLayout();
    statsLayout->setSpacing(12);

addButton = new QPushButton("Ajouter");
showButton = new QPushButton("Afficher");
modifyButton = new QPushButton("Modifier");
deleteButton = new QPushButton("Supprimer");
sortNameButton = new QPushButton("Trier par nom");
sortGpaButton = new QPushButton("Trier par GPA");
exportCsvButton = new QPushButton("Exporter CSV");
searchButton = new QPushButton("Rechercher");

addButton->setObjectName("primaryButton");
showButton->setObjectName("primaryButton");
modifyButton->setObjectName("warningButton");
deleteButton->setObjectName("dangerButton");
sortNameButton->setObjectName("secondaryButton");
sortGpaButton->setObjectName("secondaryButton");
exportCsvButton->setObjectName("successButton");
searchButton->setObjectName("primaryButton");

addButton->setMinimumHeight(44);
showButton->setMinimumHeight(44);
modifyButton->setMinimumHeight(44);
deleteButton->setMinimumHeight(44);
sortNameButton->setMinimumHeight(44);
sortGpaButton->setMinimumHeight(44);
exportCsvButton->setMinimumHeight(44);
searchButton->setMinimumHeight(44);

searchEdit = new QLineEdit();
searchEdit->setPlaceholderText("Chercher par nom ou par ID...");
searchEdit->setMinimumHeight(44);

totalLabel = new QLabel();
avgLabel = new QLabel();
licenceLabel = new QLabel();
masterLabel = new QLabel();
phdLabel = new QLabel();

totalLabel->setObjectName("statLabel");
avgLabel->setObjectName("statLabel");
licenceLabel->setObjectName("statLabel");
masterLabel->setObjectName("statLabel");
phdLabel->setObjectName("statLabel");

tableWidget = new QTableWidget();
    tableWidget->setColumnCount(6);
    tableWidget->setHorizontalHeaderLabels({"ID", "Nom", "GPA", "Type", "Bourse", "Details"});
tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
tableWidget->setSelectionMode(QAbstractItemView::SingleSelection);
tableWidget->verticalHeader()->setVisible(false);
tableWidget->setAlternatingRowColors(true);
tableWidget->setShowGrid(false);
tableWidget->verticalHeader()->setDefaultSectionSize(42);

    tableWidget->setAlternatingRowColors(true);
    tableWidget->setShowGrid(false);
    tableWidget->verticalHeader()->setDefaultSectionSize(42);

    buttonLayout->addWidget(addButton);
    buttonLayout->addWidget(showButton);
    buttonLayout->addWidget(modifyButton);
    buttonLayout->addWidget(deleteButton);
    buttonLayout->addWidget(sortNameButton);
    buttonLayout->addWidget(sortGpaButton);
    buttonLayout->addWidget(exportCsvButton);

    searchLayout->addWidget(searchEdit);
    searchLayout->addWidget(searchButton);

    statsLayout->addWidget(totalLabel);
    statsLayout->addWidget(avgLabel);
    statsLayout->addWidget(licenceLabel);
    statsLayout->addWidget(masterLabel);
    statsLayout->addWidget(phdLabel);

    QVBoxLayout *cardLayout = new QVBoxLayout(card);
    cardLayout->setContentsMargins(20, 20, 20, 20);
    cardLayout->setSpacing(16);
    cardLayout->addLayout(buttonLayout);
    cardLayout->addLayout(searchLayout);
    cardLayout->addLayout(statsLayout);
    cardLayout->addWidget(tableWidget);

    mainLayout->addWidget(titleLabel);
    mainLayout->addWidget(subtitleLabel);
    mainLayout->addWidget(card);

setStyleSheet(R"(
    QMainWindow, QWidget {
        background-color: #0b1120;
        color: #e5e7eb;
        font-family: Segoe UI;
        font-size: 14px;
    }

    QLabel {
        color: #e5e7eb;
    }

    QLabel#titleLabel {
        font-size: 32px;
        font-weight: 800;
        color: #f8fafc;
        margin-top: 10px;
    }

    QLabel#subtitleLabel {
        font-size: 15px;
        color: #94a3b8;
        margin-bottom: 10px;
    }

    QFrame#cardFrame {
        background-color: #111827;
        border: 1px solid #243244;
        border-radius: 22px;
    }

    QPushButton {
        border: none;
        border-radius: 14px;
        font-size: 15px;
        font-weight: 700;
        padding: 11px 18px;
        color: white;
    }

    QPushButton#primaryButton {
        background-color: #2563eb;
    }

    QPushButton#primaryButton:hover {
        background-color: #3b82f6;
    }

    QPushButton#secondaryButton {
        background-color: #334155;
    }

    QPushButton#secondaryButton:hover {
        background-color: #475569;
    }

    QPushButton#warningButton {
        background-color: #f59e0b;
        color: #111827;
    }

    QPushButton#warningButton:hover {
        background-color: #fbbf24;
    }

    QPushButton#dangerButton {
        background-color: #dc2626;
    }

    QPushButton#dangerButton:hover {
        background-color: #ef4444;
    }

    QPushButton#successButton {
        background-color: #16a34a;
    }

    QPushButton#successButton:hover {
        background-color: #22c55e;
    }

    QLineEdit {
        background-color: #020617;
        color: #f8fafc;
        border: 1px solid #334155;
        border-radius: 14px;
        padding: 13px;
        font-size: 15px;
    }

    QLineEdit:focus {
        border: 1px solid #3b82f6;
    }

    QLabel#statLabel {
        background-color: #020617;
        border: 1px solid #1e293b;
        border-radius: 10px;
        padding: 9px;
        color: #cbd5e1;
        font-weight: 600;
    }

    QTableWidget {
        background-color: #020617;
        alternate-background-color: #0f172a;
        color: #e5e7eb;
        border: 1px solid #243244;
        border-radius: 14px;
        font-size: 14px;
        selection-background-color: #2563eb;
        selection-color: white;
    }

    QHeaderView::section {
        background-color: #1e293b;
        color: #f8fafc;
        padding: 12px;
        border: none;
        font-size: 15px;
        font-weight: 800;
    }

    QTableWidget::item {
        padding: 10px;
        border-bottom: 1px solid #1e293b;
    }

    QScrollBar:vertical {
        background: #020617;
        width: 12px;
        margin: 0px;
        border-radius: 6px;
    }

    QScrollBar::handle:vertical {
        background: #334155;
        border-radius: 6px;
    }


    QScrollBar::handle:vertical:hover {
        background: #475569;
    }
)");

    try {
        PersistenceManager::load(manager, "../data/students.txt");
    }
    catch (...) {
    }

    connect(addButton, &QPushButton::clicked, this, &MainWindow::addStudent);
    connect(showButton, &QPushButton::clicked, this, &MainWindow::showStudents);
    connect(modifyButton, &QPushButton::clicked, this, &MainWindow::modifyStudent);
    connect(deleteButton, &QPushButton::clicked, this, &MainWindow::deleteStudent);
    connect(searchButton, &QPushButton::clicked, this, &MainWindow::searchStudents);
    connect(searchEdit, &QLineEdit::returnPressed, this, &MainWindow::searchStudents);
    connect(sortNameButton, &QPushButton::clicked, this, &MainWindow::sortByName);
    connect(sortGpaButton, &QPushButton::clicked, this, &MainWindow::sortByGpa);
    connect(exportCsvButton, &QPushButton::clicked, this, &MainWindow::exportCsv);
    connect(tableWidget, &QTableWidget::cellDoubleClicked, this, &MainWindow::onTableDoubleClicked);

    showStudents();
}

void MainWindow::addStudent() {
    bool ok;

    QStringList types;
    types << "Licence" << "Master" << "Doctorat";

    QString type = QInputDialog::getItem(this, "Type", "Choisir le type :", types, 0, false, &ok);
    if (!ok || type.isEmpty()) return;

    QString name = QInputDialog::getText(this, "Nom", "Nom complet :", QLineEdit::Normal, "", &ok);
    if (!ok || name.isEmpty()) return;

    int id = QInputDialog::getInt(this, "ID", "ID :", 1001, 0, 999999, 1, &ok);
    if (!ok) return;

    double gpa = QInputDialog::getDouble(this, "GPA", "GPA :", 3.0, 0.0, 4.0, 2, &ok);
    if (!ok) return;

    try {
        if (type == "Licence") {
            QString major = QInputDialog::getText(this, "Filière", "Filière :", QLineEdit::Normal, "", &ok);
            if (!ok || major.isEmpty()) return;

            manager.add(std::make_shared<UndergraduateStudent>(
                name.toStdString(),
                id,
                static_cast<float>(gpa),
                major.toStdString()
            ));
        } else if (type == "Master") {
            QString topic = QInputDialog::getText(this, "Sujet", "Sujet de recherche :", QLineEdit::Normal, "", &ok);
            if (!ok || topic.isEmpty()) return;

            manager.add(std::make_shared<GraduateStudent>(
                name.toStdString(),
                id,
                static_cast<float>(gpa),
                topic.toStdString()
            ));
        } else if (type == "Doctorat") {
            QString supervisor = QInputDialog::getText(this, "Encadrant", "Nom de l'encadrant :", QLineEdit::Normal, "", &ok);
            if (!ok || supervisor.isEmpty()) return;

            int year = QInputDialog::getInt(this, "Année", "Année d'étude :", 1, 1, 10, 1, &ok);
            if (!ok) return;

            manager.add(std::make_shared<PhDStudent>(
                name.toStdString(),
                id,
                static_cast<float>(gpa),
                supervisor.toStdString(),
                year
            ));
        }

        PersistenceManager::save(manager, "../data/students.txt");
        QMessageBox::information(this, "Succès", "Étudiant ajouté avec succès.");
        showStudents();
    }
    catch (const std::exception& e) {
        QMessageBox::critical(this, "Erreur", e.what());
    }
}

void MainWindow::modifyStudent() {
    bool ok;

    int currentId = QInputDialog::getInt(this, "Modifier", "Entrer l'ID de l'étudiant à modifier :", 1001, 0, 999999, 1, &ok);
    if (!ok) return;

    modifyStudentById(currentId);
}

void MainWindow::modifyStudentById(int currentId) {
    bool ok;

    std::shared_ptr<Student> currentStudent;

    try {
        currentStudent = manager.findById(currentId);
    }
    catch (const std::exception& e) {
        QMessageBox::critical(this, "Erreur", e.what());
        return;
    }

    QStringList types;
    types << "Licence" << "Master" << "Doctorat";

    QString currentType = QString::fromStdString(currentStudent->getType());
    int typeIndex = types.indexOf(currentType);

    QString type = QInputDialog::getItem(this, "Type", "Choisir le nouveau type :", types, typeIndex, false, &ok);
    if (!ok || type.isEmpty()) return;

    QString name = QInputDialog::getText(
        this,
        "Nom",
        "Nom complet :",
        QLineEdit::Normal,
        QString::fromStdString(currentStudent->getName()),
        &ok
    );
    if (!ok || name.isEmpty()) return;

    int id = QInputDialog::getInt(
        this,
        "ID",
        "ID :",
        currentStudent->getId(),
        0,
        999999,
        1,
        &ok
    );
    if (!ok) return;

    double gpa = QInputDialog::getDouble(
        this,
        "GPA",
        "GPA :",
        currentStudent->getGpa(),
        0.0,
        4.0,
        2,
        &ok
    );
    if (!ok) return;

    try {
        manager.remove(currentId);

        if (type == "Licence") {
            QString major = QInputDialog::getText(this, "Filière", "Filière :", QLineEdit::Normal, "", &ok);
            if (!ok || major.isEmpty()) throw std::runtime_error("Modification annulée.");

            manager.add(std::make_shared<UndergraduateStudent>(
                name.toStdString(),
                id,
                static_cast<float>(gpa),
                major.toStdString()
            ));
        } else if (type == "Master") {
            QString topic = QInputDialog::getText(this, "Sujet", "Sujet de recherche :", QLineEdit::Normal, "", &ok);
            if (!ok || topic.isEmpty()) throw std::runtime_error("Modification annulée.");

            manager.add(std::make_shared<GraduateStudent>(
                name.toStdString(),
                id,
                static_cast<float>(gpa),
                topic.toStdString()
            ));
        } else if (type == "Doctorat") {
            QString supervisor = QInputDialog::getText(this, "Encadrant", "Nom de l'encadrant :", QLineEdit::Normal, "", &ok);
            if (!ok || supervisor.isEmpty()) throw std::runtime_error("Modification annulée.");

            int year = QInputDialog::getInt(this, "Année", "Année d'étude :", 1, 1, 10, 1, &ok);
            if (!ok) throw std::runtime_error("Modification annulée.");

            manager.add(std::make_shared<PhDStudent>(
                name.toStdString(),
                id,
                static_cast<float>(gpa),
                supervisor.toStdString(),
                year
            ));
        }

        PersistenceManager::save(manager, "../data/students.txt");
        QMessageBox::information(this, "Succès", "Étudiant modifié avec succès.");
        showStudents();
    }
    catch (const std::exception& e) {
        try {
            manager.add(currentStudent);
        } catch (...) {
        }

        QMessageBox::critical(this, "Erreur", e.what());
    }
}

void MainWindow::fillTable(const std::vector<std::shared_ptr<Student>>& students) {
    tableWidget->setRowCount(0);

    for (int i = 0; i < static_cast<int>(students.size()); ++i) {
        auto& s = students[i];
        tableWidget->insertRow(i);

        tableWidget->setItem(i, 0, new QTableWidgetItem(QString::number(s->getId())));
        tableWidget->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(s->getName())));
        tableWidget->setItem(i, 2, new QTableWidgetItem(QString::number(s->getGpa())));
        tableWidget->setItem(i, 3, new QTableWidgetItem(QString::fromStdString(s->getType())));
        tableWidget->setItem(i, 4, new QTableWidgetItem(QString::number(s->computeScholarship())));
        tableWidget->setItem(i, 5, new QTableWidgetItem(QString::fromStdString(s->getDetails())));
    }
}

void MainWindow::updateStats() {
    auto students = manager.getAll();

    int total = static_cast<int>(students.size());
    int licenceCount = 0;
    int masterCount = 0;
    int phdCount = 0;
    double sum = 0.0;

    for (auto& s : students) {
        sum += s->getGpa();

        std::string type = s->getType();

        if (type == "Licence") licenceCount++;
        else if (type == "Master") masterCount++;
        else if (type == "Doctorat") phdCount++;
    }

    double average = total > 0 ? sum / total : 0.0;

    totalLabel->setText("Total : " + QString::number(total));
    avgLabel->setText("Moyenne GPA : " + QString::number(average, 'f', 2));
    licenceLabel->setText("Licence : " + QString::number(licenceCount));
    masterLabel->setText("Master : " + QString::number(masterCount));
    phdLabel->setText("Doctorat : " + QString::number(phdCount));
}

void MainWindow::showStudents() {
    fillTable(manager.getAll());
    updateStats();
}

void MainWindow::searchStudents() {
    QString query = searchEdit->text().trimmed();

    if (query.isEmpty()) {
        showStudents();
        return;
    }

    std::vector<std::shared_ptr<Student>> results;

    bool isNumber = true;

    for (QChar c : query) {
        if (!c.isDigit()) {
            isNumber = false;
            break;
        }
    }

    if (isNumber) {
        try {
            auto student = manager.findById(query.toInt());
            results.push_back(student);
        } catch (...) {
        }
    } else {
        QString queryLower = query.toLower();

        for (auto& s : manager.getAll()) {
            QString name = QString::fromStdString(s->getName()).toLower();

            if (name.contains(queryLower)) {
                results.push_back(s);
            }
        }
    }

    fillTable(results);

    if (results.empty()) {
        QMessageBox::information(this, "Recherche", "Aucun étudiant trouvé.");
    }
}

void MainWindow::sortByName() {
    auto students = manager.getAll();

    std::sort(students.begin(), students.end(),
              [](const std::shared_ptr<Student>& a, const std::shared_ptr<Student>& b) {
                  return a->getName() < b->getName();
              });

    fillTable(students);
    updateStats();
}

void MainWindow::sortByGpa() {
    auto students = manager.getAll();

    std::sort(students.begin(), students.end(),
              [](const std::shared_ptr<Student>& a, const std::shared_ptr<Student>& b) {
                  return a->getGpa() > b->getGpa();
              });

    fillTable(students);
    updateStats();
}

void MainWindow::deleteStudent() {
    bool ok;

    int id = QInputDialog::getInt(this, "Supprimer", "Entrer l'ID de l'étudiant :", 1001, 0, 999999, 1, &ok);
    if (!ok) return;

    try {
        manager.remove(id);
        PersistenceManager::save(manager, "../data/students.txt");
        QMessageBox::information(this, "Succès", "Étudiant supprimé avec succès.");
        showStudents();
    }
    catch (const std::exception& e) {
        QMessageBox::critical(this, "Erreur", e.what());
    }
}

void MainWindow::exportCsv() {
    QString fileName = QFileDialog::getSaveFileName(
        this,
        "Exporter en CSV",
        "etudiants.csv",
        "CSV Files (*.csv)"
    );

    if (fileName.isEmpty()) return;

    QFile file(fileName);

    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Erreur", "Impossible d'ouvrir le fichier.");
        return;
    }

    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);

    out << "ID;Nom;GPA;Type;Bourse;Details\n";

    auto students = manager.getAll();

    for (auto& s : students) {
        out << s->getId() << ";"
            << "\"" << QString::fromStdString(s->getName()) << "\";"
            << s->getGpa() << ";"
            << "\"" << QString::fromStdString(s->getType()) << "\";"
            << s->computeScholarship() << ";"
            << "\"" << QString::fromStdString(s->getDetails()) << "\"\n";
    }

    file.close();

    QMessageBox::information(this, "Succès", "Export CSV effectué avec succès.");
}

void MainWindow::onTableDoubleClicked(int row, int column) {
    Q_UNUSED(column);

    QTableWidgetItem *item = tableWidget->item(row, 0);

    if (!item) return;

    int id = item->text().toInt();

    modifyStudentById(id);
}