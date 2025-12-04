#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QToolBar>
#include <QStyle>
#include <QMenu>
#include <QAction>
#include <QTimer>
#include <QPushButton>
#include <QApplication>

// Конструктор запускається при старті
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Створюємо наші головні об'єкти: школу (дані) і діалог (вікно додавання)
    m_pSchool = new CLanguageSchool();
    m_pCourseDialog = new CourseDialog(this);

    m_sCurrentFilePath = ""; // Поки що файл не обрано
    setSchoolLoaded(false);  // Блокуємо кнопки, поки не відкриємо школу
    setDirty(false);         // Змін ще немає

    // Налаштування таблиці
    ui->tableWidget_Courses->horizontalHeader()->setSectionResizeMode(QHeaderView::ResizeToContents);
    ui->tableWidget_Courses->horizontalHeader()->setSectionResizeMode(4, QHeaderView::Stretch); // Розтягуємо колонку адреси
    ui->tableWidget_Courses->setEditTriggers(QAbstractItemView::NoEditTriggers); // Забороняємо редагувати кліком
    ui->tableWidget_Courses->setSelectionBehavior(QAbstractItemView::SelectRows); // Виділяємо цілий рядок
    ui->tableWidget_Courses->setSelectionMode(QAbstractItemView::SingleSelection); // Тільки один рядок за раз

    ui->pb_ShowAll->setText("Скинути фільтри");

    // Контекстне меню
    ui->tableWidget_Courses->setContextMenuPolicy(Qt::CustomContextMenu);
    connect(ui->tableWidget_Courses, &QWidget::customContextMenuRequested, this, &MainWindow::on_tableContextMenuRequested);

    // Підказки
    ui->pb_CreateCourse->setToolTip("Натисніть, щоб додати новий мовний курс");
    ui->pb_Filter->setToolTip("Застосувати обрані критерії фільтрації");
    ui->pb_ShowAll->setToolTip("Очистити всі поля фільтрації та показати повний список");
    ui->pb_Register->setToolTip("Записати обраного студента на курс");
    ui->check_FilterOnline->setToolTip("Показати онлайн курси");
    ui->check_FilterOffline->setToolTip("Показати офлайн курси (в аудиторії)");

    // Тулбар
    QToolBar* toolbar = addToolBar("Головна панель");

    // Кнопка Відкрити
    QAction* actOpen = toolbar->addAction(style()->standardIcon(QStyle::SP_DialogOpenButton), "Відкрити");
    actOpen->setToolTip("Відкрити файл школи");
    connect(actOpen, &QAction::triggered, this, &MainWindow::on_actionLoad_School_triggered);

    // Кнопка Зберегти
    QAction* actSave = toolbar->addAction(style()->standardIcon(QStyle::SP_DialogSaveButton), "Зберегти");
    actSave->setToolTip("Зберегти зміни у файл");
    connect(actSave, &QAction::triggered, this, &MainWindow::on_actionSave_School_triggered);

    // Кнопка Зберегти як
    QAction* actSaveAs = toolbar->addAction(style()->standardIcon(QStyle::SP_DriveFDIcon), "Зберегти як...");
    actSaveAs->setToolTip("Зберегти школу у новий файл");
    connect(actSaveAs, &QAction::triggered, this, &MainWindow::on_actionSaveAs_School_triggered);
    // Кнопка Імпортувати окремо курс
    QAction* actImport = toolbar->addAction(style()->standardIcon(QStyle::SP_ArrowDown), "Імпорт курсу");
    actImport->setToolTip("Завантажити окремий курс з файлу");
    connect(actImport, &QAction::triggered, this, &MainWindow::on_actionImportCourse_triggered);
    toolbar->addSeparator(); // Розділювач

    // Кнопка Додати курс
    QAction* actAdd = toolbar->addAction(style()->standardIcon(QStyle::SP_FileIcon), "Новий курс");
    actAdd->setToolTip("Створити новий курс");
    connect(actAdd, &QAction::triggered, this, &MainWindow::on_pb_CreateCourse_clicked);

    // Підключаємо сигнали для пошуку та кліків у списках
    connect(ui->listWidget_Clients, &QListWidget::itemClicked, this, &MainWindow::on_listWidget_Clients_itemClicked);
    connect(ui->lineEdit_ClientSearch, &QLineEdit::textChanged, this, &MainWindow::on_lineEdit_ClientSearch_textChanged);

    // Початкові налаштування сортування
    m_eLastSortType = SortType::None;
    m_eLastSortOrder = Qt::AscendingOrder;

    // Запускаємо вітальне вікно одразу після відкриття програми
    QTimer::singleShot(0, this, &MainWindow::askForInitialAction);
}

//   Деструктор
MainWindow::~MainWindow()
{
    delete ui;
    delete m_pSchool;       // Видаляємо об'єкт школи
    delete m_pCourseDialog; // Видаляємо діалог
}

//  Подія закриття вікна
void MainWindow::closeEvent(QCloseEvent *event)
{
    // Якщо є незбережені зміни, питаємо користувача
    if (m_bIsDirty) {
        QMessageBox msgBox(this);
        msgBox.setWindowTitle("Підтвердіть вихід");
        msgBox.setText("У вас є незбережені зміни. Зберегти їх перед виходом?");
        msgBox.setIcon(QMessageBox::Question);

        msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);
        msgBox.setDefaultButton(QMessageBox::Yes);

        // Робимо кнопки українською
        msgBox.setButtonText(QMessageBox::Yes, "Так");
        msgBox.setButtonText(QMessageBox::No, "Ні");
        msgBox.setButtonText(QMessageBox::Cancel, "Відмінити");

        int resBtn = msgBox.exec();

        if (resBtn == QMessageBox::Cancel) {
            event->ignore(); // Скасувати вихід
        } else if (resBtn == QMessageBox::Yes) {
            if (saveSchool()) event->accept(); // Зберегти і вийти
            else event->ignore(); // Якщо не вдалося зберегти - не виходимо
        } else {
            event->accept(); // Вийти без збереження
        }
    } else {
        event->accept(); // Просто вийти
    }
}

// Подія показу вікна
void MainWindow::showEvent(QShowEvent *event)
{
    QMainWindow::showEvent(event);
    static bool bFirstShow = true;
    if (bFirstShow) {
        bFirstShow = false;
        ui->dockWidget_Controls->resize(ui->dockWidget_Controls->minimumSizeHint().width(), ui->dockWidget_Controls->height());
    }
}

// Блокування/розблокування інтерфейсу
void MainWindow::setSchoolLoaded(bool bIsLoaded)
{
    ui->dockWidget_Controls->setEnabled(bIsLoaded); // Вмикаємо або вимикаємо панель керування
    ui->tableWidget_Courses->clearContents();
    ui->tableWidget_Courses->setRowCount(0);

    if (!bIsLoaded) {
        ui->statusbar->showMessage("Будь ласка, оберіть 'Файл' -> 'Завантажити школу...' або створіть нову", 0);
    } else {
        ui->statusbar->clearMessage();
    }
}

//  Оновлення таблиці курсів
void MainWindow::updateTableWidget(QVector<CCourse> coursesToShow)
{
    // Запам'ятовуємо список курсів
    m_vCurrentTableCourses = coursesToShow;

    ui->tableWidget_Courses->clearContents();
    ui->tableWidget_Courses->setRowCount(coursesToShow.size());

    // Проходимо по кожному курсу і додаємо його в таблицю
    for (int row = 0; row < coursesToShow.size(); ++row)
    {
        const CCourse& course = coursesToShow[row];

        auto setCell = [&](int col, const QString& txt) {
            ui->tableWidget_Courses->setItem(row, col, new QTableWidgetItem(txt));
        };

        setCell(0, course.getLanguage());
        setCell(1, course.getLevel());
        setCell(2, course.getTeacher());
        setCell(3, QString::number(course.getPrice()));

        // Якщо курс офлайн - пишемо адресу, якщо онлайн - пишемо "Онлайн"
        QString sLocation;
        if (course.isOnline()) {
            sLocation = "Онлайн";
        } else {
            sLocation = course.getAddress();
            if (sLocation.isEmpty()) sLocation = "Офлайн (адреса не вказана)";
        }
        setCell(4, sLocation);

        // Додаємо кнопку Редагувати
        QPushButton* pEditButton = new QPushButton("Редагувати", this);
        connect(pEditButton, &QPushButton::clicked, [this, row]() {
            this->onTableEditButtonPressed(row);
        });
        ui->tableWidget_Courses->setCellWidget(row, 5, pEditButton);
    }
}

//  Оновлення випадаючих списків фільтрів
void MainWindow::updateAllComboBoxes()
{
    if (!m_pSchool) return;

    // Збираємо всі унікальні мови, рівні та викладачів
    QSet<QString> uniqueLangs, uniqueLevels, uniqueTeachers;
    QVector<CCourse> allCourses = m_pSchool->getAllCourses();

    for (const CCourse& course : allCourses) {
        uniqueLangs.insert(course.getLanguage());
        uniqueLevels.insert(course.getLevel());
        uniqueTeachers.insert(course.getTeacher());
    }

    // Заповнюємо списки фільтрації
    setupComboBox(ui->comboBox_FilterLang, uniqueLangs, true);
    setupComboBox(ui->comboBox_FilterLevel, uniqueLevels, true);
    setupComboBox(ui->comboBox_FilterTeacher, uniqueTeachers, true);

    // Заповнюємо список мов для реєстрації
    setupComboBox(ui->comboBox_RegLang, uniqueLangs, false);

    ui->comboBox_RegLevel->clear();
    ui->comboBox_RegDetails->clear();

    // Передаємо адреси в діалогове вікно створення курсу
    m_pCourseDialog->setAddressList(m_pSchool->getAllAddresses());
}

// Допоміжна функція для заповнення ComboBox
void MainWindow::setupComboBox(QComboBox* box, const QSet<QString>& items, bool addEmptyRow)
{
    box->blockSignals(true); // Блокуємо сигнали
    box->clear();
    if (addEmptyRow) box->addItem(""); // Додаємо пустий рядок для фільтру

    QStringList list = items.values();
    list.sort();
    box->addItems(list);

    box->blockSignals(false);
}

// Збереження та завантаження файлів

// Встановлює статус Змінено
void MainWindow::setDirty(bool bDirty)
{
    m_bIsDirty = bDirty;
    QString sTitle = "Менеджер мовної школи";
    if (!m_sCurrentFilePath.isEmpty()) {
        sTitle = QFileInfo(m_sCurrentFilePath).fileName();
    }
    if (bDirty) sTitle += " [*]";
    this->setWindowTitle(sTitle);
}

bool MainWindow::saveSchool()
{
    // Якщо файл ще не створено, питаємо куди зберігати
    QString sFilename = m_sCurrentFilePath;
    if (sFilename.isEmpty()) {
        sFilename = QFileDialog::getSaveFileName(this, "Зберегти школу", "", "Файли даних (*.dat *.txt)");
    }
    if (sFilename.isEmpty()) return false;

    QFile file(sFilename);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream outStream(&file);
        // Використовуємо перевантажений оператор << з класу школи
        outStream << (*m_pSchool);
        file.close();
        ui->statusbar->showMessage("Школу успішно збережено!", 3000);
        m_sCurrentFilePath = sFilename;
        setDirty(false);
        return true;
    } else {
        QMessageBox::critical(this, "Помилка", "Не вдалося зберегти файл.");
        return false;
    }
}

void MainWindow::on_actionLoad_School_triggered()
{
    // Якщо є зміни, пропонуємо зберегти перед відкриттям нового файлу
    if (m_bIsDirty) {
        QMessageBox msgBox(this);
        msgBox.setWindowTitle("Зміни");
        msgBox.setText("У вас є незбережені зміни. Зберегти?");
        msgBox.setIcon(QMessageBox::Question);

        msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel);
        msgBox.setDefaultButton(QMessageBox::Yes);
        msgBox.setButtonText(QMessageBox::Yes, "Так");
        msgBox.setButtonText(QMessageBox::No, "Ні");
        msgBox.setButtonText(QMessageBox::Cancel, "Відмінити");

        int resBtn = msgBox.exec();

        if (resBtn == QMessageBox::Cancel) return;
        if (resBtn == QMessageBox::Yes) if(!saveSchool()) return;
    }

    QString sFilename = QFileDialog::getOpenFileName(this, "Завантажити школу", "", "Файли даних (*.dat *.txt)");
    if (sFilename.isEmpty()) return;

    QFile file(sFilename);
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream inStream(&file);

        // Створюємо тимчасову школу для перевірки файлу
        CLanguageSchool tempSchool;
        inStream >> tempSchool;

        // Чи файл не пошкоджений
        if (inStream.status() == QTextStream::ReadCorruptData || inStream.status() != QTextStream::Ok) {
            QMessageBox::critical(this, "Помилка", "Цей файл пошкоджений або має неправильний формат!\nЗавантаження скасовано.");
            file.close();
            return;
        }

        *m_pSchool = tempSchool;

        file.close();
        setSchoolLoaded(true);
        updateAllComboBoxes();
        on_pb_ShowAll_clicked(); // Оновлюємо таблицю і скидаємо фільтри
        on_pb_RefreshClients_clicked();
        ui->statusbar->showMessage("Школу завантажено!", 3000);
        m_sCurrentFilePath = sFilename;
        setDirty(false);
    } else {
        QMessageBox::critical(this, "Помилка", "Не вдалося прочитати файл.");
    }
}

void MainWindow::on_actionSave_School_triggered() { saveSchool(); }
void MainWindow::on_actionExit_triggered() { this->close(); }

// Функція Зберегти як
void MainWindow::on_actionSaveAs_School_triggered()
{
    QString sFilename = QFileDialog::getSaveFileName(this, "Зберегти як...", "", "Файли даних (*.dat *.txt)");
    if (sFilename.isEmpty()) return;
    m_sCurrentFilePath = sFilename;
    saveSchool();
    setDirty(false);
}

// Керування Фільтри та Сортування

// Кнопка Скинути фільтри
void MainWindow::on_pb_ShowAll_clicked()
{
    // Скидаємо всі поля фільтрації на початкові значення
    ui->comboBox_FilterLang->setCurrentIndex(0);
    ui->comboBox_FilterLevel->setCurrentIndex(0);
    ui->comboBox_FilterTeacher->setCurrentIndex(0);
    ui->spinBox_FilterPrice->setValue(0.0);
    ui->check_FilterOnline->setChecked(true);
    ui->check_FilterOffline->setChecked(true);

    // Скидаємо вигляд кнопок сортування
    ui->pb_SortByPrice->setText("Сорт. за ціною");
    ui->pb_SortByLevel->setText("Сорт. за рівнем");

    // Скидаємо логіку сортування
    m_eLastSortType = SortType::None;
    m_eLastSortOrder = Qt::AscendingOrder;

    // Оновлюємо таблицю
    on_pb_Filter_clicked();

    ui->statusbar->showMessage("Фільтри та сортування скинуто.", 3000);
}

// Застосування фільтрів
void MainWindow::on_pb_Filter_clicked()
{
    QString sLang = ui->comboBox_FilterLang->currentText();
    QString sLevel = ui->comboBox_FilterLevel->currentText();
    QString sTeacher = ui->comboBox_FilterTeacher->currentText();
    double dMaxPrice = ui->spinBox_FilterPrice->value();

    bool bShowOnline = ui->check_FilterOnline->isChecked();
    bool bShowOffline = ui->check_FilterOffline->isChecked();

    // Отримуємо відфільтрований список від класу школи
    QVector<CCourse> filteredCourses = m_pSchool->getFilteredCourses(
        sLang, sLevel, sTeacher,
        bShowOnline, bShowOffline,
        (dMaxPrice == 0.0) ? 0.0 : dMaxPrice
        );

    updateTableWidget(filteredCourses);
    ui->statusbar->showMessage(QString("Знайдено %1 курс(ів).").arg(filteredCourses.size()), 3000);
}

// Сортування за ціною
void MainWindow::on_pb_SortByPrice_clicked()
{
    // Визначаємо порядок сортування (зростання/спадання)
    Qt::SortOrder newOrder = (m_eLastSortType == SortType::ByPrice && m_eLastSortOrder == Qt::AscendingOrder)
                                 ? Qt::DescendingOrder : Qt::AscendingOrder;

    m_eLastSortType = SortType::ByPrice;
    m_eLastSortOrder = newOrder;

    m_pSchool->sortByPrice(newOrder); // Сортуємо
    setDirty(true);

    on_pb_Filter_clicked(); // Оновлюємо вигляд

    ui->pb_SortByPrice->setText(QString("Ціна %1").arg(newOrder == Qt::AscendingOrder ? "▲" : "▼"));
    ui->pb_SortByLevel->setText("Рівень");
}

// Сортування за рівнем
void MainWindow::on_pb_SortByLevel_clicked()
{
    Qt::SortOrder newOrder = (m_eLastSortType == SortType::ByLevel && m_eLastSortOrder == Qt::AscendingOrder)
    ? Qt::DescendingOrder : Qt::AscendingOrder;

    m_eLastSortType = SortType::ByLevel;
    m_eLastSortOrder = newOrder;

    m_pSchool->sortByLevel(newOrder);
    setDirty(true);

    on_pb_Filter_clicked();

    ui->pb_SortByLevel->setText(QString("Рівень %1").arg(newOrder == Qt::AscendingOrder ? "▲" : "▼"));
    ui->pb_SortByPrice->setText("Ціна");
}

// Кнопка Створити новий курс
void MainWindow::on_pb_CreateCourse_clicked()
{
    m_pCourseDialog->setWindowTitle("Новий курс");
    m_pCourseDialog->clearFields();
    m_pCourseDialog->setAddressList(m_pSchool->getAllAddresses());

    // Якщо користувач натиснув Зберегти у діалозі
    if (m_pCourseDialog->exec() == QDialog::Accepted)
    {
        CCourse newCourse = m_pCourseDialog->getCourseData();
        m_pSchool->addCourse(newCourse);
        if (!newCourse.getAddress().isEmpty()) {
            m_pSchool->addAddress(newCourse.getAddress());
        }
        updateTableWidget(m_pSchool->getAllCourses());
        updateAllComboBoxes();
        setDirty(true);
    }
}

// Слот для кнопки редагувати в таблиці
void MainWindow::onTableEditButtonPressed(int nRow)
{
    if (nRow < 0 || nRow >= m_vCurrentTableCourses.size()) return;

    CCourse courseToEdit = m_vCurrentTableCourses[nRow];

    m_pCourseDialog->setWindowTitle("Редагувати курс");
    m_pCourseDialog->setAddressList(m_pSchool->getAllAddresses());
    m_pCourseDialog->setCourseData(courseToEdit);

    int iDialogResult = m_pCourseDialog->exec();

    if (iDialogResult == QDialog::Accepted)
    {
        // Оновлюємо дані
        CCourse updatedData = m_pCourseDialog->getCourseData();
        m_pSchool->updateCourse(courseToEdit.getUUID(), updatedData);
        if (!updatedData.getAddress().isEmpty()) {
            m_pSchool->addAddress(updatedData.getAddress());
        }
        setDirty(true);
    }
    else if (m_pCourseDialog->isDeleteRequested())
    {
        // Видалити в діалозі
        QMessageBox msgBox(this);
        msgBox.setWindowTitle("Видалення");
        msgBox.setText("Ви точно хочете видалити цей курс?");
        msgBox.setIcon(QMessageBox::Warning);

        msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::Cancel);
        msgBox.setDefaultButton(QMessageBox::Cancel);
        msgBox.setButtonText(QMessageBox::Yes, "Так");
        msgBox.setButtonText(QMessageBox::Cancel, "Відмінити");

        int resBtn = msgBox.exec();

        if (resBtn == QMessageBox::Yes) {
            m_pSchool->deleteCourse(courseToEdit.getUUID());
            setDirty(true);
            on_pb_RefreshClients_clicked();
        }
    }

    if (iDialogResult == QDialog::Accepted || m_pCourseDialog->isDeleteRequested()) {
        on_pb_Filter_clicked();
        updateAllComboBoxes();
    }
}


// Логіка вкладки Реєстрація

// Вмикаємо поля, коли ввели ім'я
void MainWindow::on_lineEdit_RegName_textChanged(const QString &text)
{
    bool bEnabled = !text.isEmpty();
    ui->comboBox_RegLang->setEnabled(bEnabled);
    if (!bEnabled) {
        ui->comboBox_RegLevel->setEnabled(false);
        ui->comboBox_RegDetails->setEnabled(false);
        ui->pb_Register->setEnabled(false);
    } else {
        on_comboBox_RegLang_currentIndexChanged(ui->comboBox_RegLang->currentIndex());
    }
}

// Коли обрали мову з'являються рівні
void MainWindow::on_comboBox_RegLang_currentIndexChanged(int index)
{
    QString sLang = ui->comboBox_RegLang->itemText(index);
    if (sLang.isEmpty()) return;

    QSet<QString> uniqueLevels;
    for (const CCourse& course : m_pSchool->getAllCourses()) {
        if (course.getLanguage() == sLang) uniqueLevels.insert(course.getLevel());
    }

    setupComboBox(ui->comboBox_RegLevel, uniqueLevels, false);
    ui->comboBox_RegLevel->setEnabled(uniqueLevels.size() > 0);

    if (uniqueLevels.size() > 0) on_comboBox_RegLevel_currentIndexChanged(0);
}

// Коли обрали рівень з'являються курси
void MainWindow::on_comboBox_RegLevel_currentIndexChanged(int index)
{
    QString sLang = ui->comboBox_RegLang->currentText();
    QString sLevel = ui->comboBox_RegLevel->itemText(index);

    ui->comboBox_RegDetails->blockSignals(true);
    ui->comboBox_RegDetails->clear();

    int iFoundCourses = 0;
    for (const CCourse& course : m_pSchool->getAllCourses()) {
        if (course.getLanguage() == sLang && course.getLevel() == sLevel) {
            QString sDisplay = QString("%1 (%2) - %3 грн").arg(course.getTeacher()).arg(course.isOnline() ? "Онлайн" : "Офлайн").arg(course.getPrice());
            ui->comboBox_RegDetails->addItem(sDisplay, course.getUUID()); // Приховуємо ID курсу
            iFoundCourses++;
        }
    }
    ui->comboBox_RegDetails->setEnabled(iFoundCourses > 0);
    ui->comboBox_RegDetails->blockSignals(false);
    ui->pb_Register->setEnabled(false);

    if (iFoundCourses > 0) on_comboBox_RegDetails_currentIndexChanged(ui->comboBox_RegDetails->currentIndex());
}

void MainWindow::on_comboBox_RegDetails_currentIndexChanged(int index)
{
    ui->pb_Register->setEnabled(index != -1);
}

// Кнопка Зареєструвати
void MainWindow::on_pb_Register_clicked()
{
    QString sName = ui->lineEdit_RegName->text();
    QString sUUID = ui->comboBox_RegDetails->currentData().toString();

    if (sName.isEmpty() || sUUID.isEmpty()) return;

    m_pSchool->registerUserForCourse(sName, sUUID);

    on_pb_RefreshClients_clicked();
    ui->statusbar->showMessage(QString("Клієнта '%1' зареєстровано!").arg(sName), 3000);
    setDirty(true);
    ui->lineEdit_RegName->clear();
}

// Клієнти та Пошук

void MainWindow::on_pb_RefreshClients_clicked()
{
    ui->listWidget_Clients->clear();
    ui->listWidget_Clients->addItems(m_pSchool->getAllClients());
    ui->listWidget_ClientCourses->clear();
}

// курси окремого клієнта
void MainWindow::on_listWidget_Clients_itemClicked(QListWidgetItem *item)
{
    QString sClientName = item->text();
    ui->listWidget_ClientCourses->clear();

    QVector<CCourse> clientCourses = m_pSchool->getCoursesForClient(sClientName);

    if (clientCourses.isEmpty()) {
        ui->listWidget_ClientCourses->addItem("Немає курсів");
        return;
    }

    double dTotalSum = 0.0;
    const double dDiscountRate = 0.90;

    for (int i = 0; i < clientCourses.size(); ++i)
    {
        const CCourse& c = clientCourses[i];
        double dPrice = c.getPrice();
        QString sNote = "";

        // Знижка для всіх курсів, окрім першого
        if (i > 0) {
            dPrice *= dDiscountRate;
            sNote = " (Знижка 10%)";
        }
        dTotalSum += dPrice;

        QString sLocation;
        if (c.isOnline()) {
            sLocation = "Online";
        } else {
            sLocation = c.getAddress();
            if (sLocation.isEmpty()) sLocation = "Offline";
        }

        QString sLine = QString("%1 | %2 | %3 | %4 | %5 грн%6")
                            .arg(c.getLanguage())
                            .arg(c.getLevel())
                            .arg(c.getTeacher())
                            .arg(sLocation)
                            .arg(QString::number(dPrice, 'f', 2))
                            .arg(sNote);

        ui->listWidget_ClientCourses->addItem(sLine);
    }

    ui->listWidget_ClientCourses->addItem("");
    QListWidgetItem* pTotalItem = new QListWidgetItem(QString("РАЗОМ: %1 грн").arg(QString::number(dTotalSum, 'f', 2)));
    QFont font = pTotalItem->font();
    font.setBold(true);
    pTotalItem->setFont(font);
    ui->listWidget_ClientCourses->addItem(pTotalItem);
}

// пошук клієнтів
void MainWindow::on_lineEdit_ClientSearch_textChanged(const QString &text)
{
    ui->listWidget_Clients->clear();
    QStringList all = m_pSchool->getAllClients();

    if (text.isEmpty()) {
        ui->listWidget_Clients->addItems(all);
    } else {
        QStringList filtered = all.filter(text, Qt::CaseInsensitive);
        ui->listWidget_Clients->addItems(filtered);
    }
}

//  контекстне меню
void MainWindow::on_tableContextMenuRequested(const QPoint &pos)
{
    QTableWidgetItem *item = ui->tableWidget_Courses->itemAt(pos);
    if (!item) return;

    int row = item->row();
    QMenu menu(this);

    QAction* editAction = menu.addAction("Редагувати");
    QAction* exportAction = menu.addAction("Експортувати курс у файл");
    QAction* deleteAction = menu.addAction("Видалити");

    QAction* selectedItem = menu.exec(ui->tableWidget_Courses->mapToGlobal(pos));

    if (selectedItem == editAction) {
        onTableEditButtonPressed(row);
    }
    else if (selectedItem == exportAction) {
        on_actionExportCourse_triggered(row);
    }
    else if (selectedItem == deleteAction) {
        if (row < 0 || row >= m_vCurrentTableCourses.size()) return;
        CCourse courseToDelete = m_vCurrentTableCourses[row];

        QMessageBox msgBox(this);
        msgBox.setWindowTitle("Видалення");
        msgBox.setText(QString("Видалити курс '%1'?").arg(courseToDelete.getLanguage()));
        msgBox.setIcon(QMessageBox::Warning);

        msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::Cancel);
        msgBox.setDefaultButton(QMessageBox::Cancel);
        msgBox.setButtonText(QMessageBox::Yes, "Так");
        msgBox.setButtonText(QMessageBox::Cancel, "Відмінити");

        int resBtn = msgBox.exec();

        if (resBtn == QMessageBox::Yes) {
            m_pSchool->deleteCourse(courseToDelete.getUUID());
            setDirty(true);
            on_pb_Filter_clicked();
            updateAllComboBoxes();
            on_pb_RefreshClients_clicked();
        }
    }
}

//  Стартове вікно
void MainWindow::askForInitialAction()
{
    QMessageBox msgBox(this);
    msgBox.setWindowTitle("Вітаємо!");
    msgBox.setText("Ласкаво просимо до Менеджера мовної школи.");
    msgBox.setInformativeText("Оберіть дію:");

    // Заборона ескейп
    msgBox.setEscapeButton(nullptr);

    // Кнопки Завантажити, Створити, Вихід
    QPushButton *loadBtn = msgBox.addButton("Завантажити файл", QMessageBox::AcceptRole);
    QPushButton *newBtn = msgBox.addButton("Створити нову школу", QMessageBox::ActionRole);
    QPushButton *exitBtn = msgBox.addButton("Вийти з програми", QMessageBox::RejectRole);

    exitBtn->setStyleSheet("color: #b00000; font-weight: bold;");

    msgBox.exec();

    if (msgBox.clickedButton() == loadBtn) {
        on_actionLoad_School_triggered();
        if (!ui->dockWidget_Controls->isEnabled()) {
            QTimer::singleShot(0, this, &MainWindow::askForInitialAction);
        }
    }
    else if (msgBox.clickedButton() == newBtn) {
        m_pSchool = new CLanguageSchool();
        setSchoolLoaded(true);
        updateAllComboBoxes();
        ui->statusbar->showMessage("Створено нову школу. Додайте курси.", 5000);
    }
    else if (msgBox.clickedButton() == exitBtn) {
        // Закриваємо програму
        QApplication::quit();
    }
}
// Експорт курсу в файл
void MainWindow::on_actionExportCourse_triggered(int row)
{
    if (row < 0 || row >= m_vCurrentTableCourses.size()) return;

    CCourse courseToExport = m_vCurrentTableCourses[row];

    // course_Мова_Рівень.txt
    QString defaultName = QString("course_%1_%2.txt").arg(courseToExport.getLanguage(), courseToExport.getLevel());

    QString sFilename = QFileDialog::getSaveFileName(this, "Експортувати курс", defaultName, "Файли курсу (*.txt)");
    if (sFilename.isEmpty()) return;

    QFile file(sFilename);
    if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QTextStream outStream(&file);

        // Унікальний заголовок для одного курсу
        outStream << "SINGLE_COURSE_DATA" << "\n";

        // оператор << з CCourse
        outStream << courseToExport;

        file.close();
        ui->statusbar->showMessage("Курс успішно експортовано!", 3000);
    } else {
        QMessageBox::critical(this, "Помилка", "Не вдалося зберегти файл.");
    }
}

// Імпорт курсу з файлу
void MainWindow::on_actionImportCourse_triggered()
{
    QString sFilename = QFileDialog::getOpenFileName(this, "Імпортувати курс", "", "Файли курсу (*.txt)");
    if (sFilename.isEmpty()) return;

    QFile file(sFilename);
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream inStream(&file);

        // Перевіряємо заголовок
        QString header = inStream.readLine();
        if (header != "SINGLE_COURSE_DATA") {
            QMessageBox::critical(this, "Помилка", "Цей файл не містить даних окремого курсу (неправильний формат)!");
            file.close();
            return;
        }

        // Читаємо курс
        CCourse newCourse;
        inStream >> newCourse; // оператор >> з CCourse

        // ID файла
        m_pSchool->addCourse(newCourse);

        if (!newCourse.getAddress().isEmpty()) {
            m_pSchool->addAddress(newCourse.getAddress());
        }

        file.close();

        updateTableWidget(m_pSchool->getAllCourses());
        updateAllComboBoxes();
        setDirty(true);

        ui->statusbar->showMessage("Курс успішно імпортовано!", 3000);

        // Показуємо повідомлення
        QMessageBox::information(this, "Успіх", QString("Курс '%1' (%2) успішно додано до списку!") .arg(newCourse.getLanguage(), newCourse.getLevel()));

    }
    else {
        QMessageBox::critical(this, "Помилка", "Не вдалося прочитати файл.");
    }
}
