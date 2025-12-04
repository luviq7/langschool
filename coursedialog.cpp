#include "coursedialog.h"
#include "ui_coursedialog.h"
#include <QDebug>
#include <QPushButton>

CourseDialog::CourseDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::CourseDialog),
    m_bDeleteRequested(false)
{
    ui->setupUi(this);

    ui->buttonBox->button(QDialogButtonBox::Cancel)->setText("Відмінити");
    ui->buttonBox->button(QDialogButtonBox::Ok)->setText("Зберегти");


    QPushButton* pDeleteButton = new QPushButton("Видалити", this);
    pDeleteButton->setStyleSheet("color: red; font-weight: bold;");
    ui->buttonBox->addButton(pDeleteButton, QDialogButtonBox::DestructiveRole);

    connect(pDeleteButton, &QPushButton::clicked, this, &CourseDialog::onDeleteButtonPressed);

    // Ініціалізація стану полів залежно від чекбокса
    on_checkBox_isOnline_toggled(ui->checkBox_isOnline->isChecked());
}

CourseDialog::~CourseDialog()
{
    delete ui;
}

// Перевизначення методу accept для валідації введених даних
void CourseDialog::accept()
{
    // Перевірка поля "Мова"
    if (ui->lineEdit_Lang->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Помилка", "Будь ласка, введіть назву мови!");
        ui->lineEdit_Lang->setFocus();
        return;
    }

    // Перевірка поля "Викладач"
    if (ui->lineEdit_Teacher->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Помилка", "Будь ласка, введіть ім'я викладача!");
        ui->lineEdit_Teacher->setFocus();
        return;
    }

    // Перевірка адреси для офлайн курсів
    if (!ui->checkBox_isOnline->isChecked() && ui->comboBox_Address->currentText().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Помилка", "Для офлайн курсу потрібно вказати адресу!");
        ui->comboBox_Address->setFocus();
        return;
    }

    // Якщо всі дані коректні, викликаємо базовий метод
    QDialog::accept();
}

// Очищення полів форми для створення нового курсу
void CourseDialog::clearFields()
{
    ui->lineEdit_Lang->clear();
    ui->comboBox_Level->setCurrentIndex(0);
    ui->lineEdit_Teacher->clear();
    ui->spinBox_Price->setValue(0.0);
    ui->checkBox_isOnline->setChecked(false);
    ui->comboBox_Address->setCurrentIndex(-1);
    ui->comboBox_Address->setEditText("");

    m_sOriginalUUID = "";
    m_bDeleteRequested = false;

    on_checkBox_isOnline_toggled(false);
}

// Заповнення форми даними існуючого курсу
void CourseDialog::setCourseData(const CCourse &course)
{
    ui->lineEdit_Lang->setText(course.getLanguage());
    ui->comboBox_Level->setCurrentText(course.getLevel());
    ui->lineEdit_Teacher->setText(course.getTeacher());
    ui->spinBox_Price->setValue(course.getPrice());

    ui->comboBox_Address->setEditText(course.getAddress());
    ui->checkBox_isOnline->setChecked(course.isOnline());

    m_sOriginalUUID = course.getUUID();
    m_bDeleteRequested = false;

    on_checkBox_isOnline_toggled(course.isOnline());
}

// Формування об'єкта курсу на основі введених даних
CCourse CourseDialog::getCourseData() const
{
    QString lang = ui->lineEdit_Lang->text();
    QString level = ui->comboBox_Level->currentText();
    QString teacher = ui->lineEdit_Teacher->text();
    double price = ui->spinBox_Price->value();
    bool isOnline = ui->checkBox_isOnline->isChecked();

    QString addr = "";
    if (!isOnline) {
        addr = ui->comboBox_Address->currentText();
    }

    return CCourse(lang, level, teacher, price, isOnline, addr, m_sOriginalUUID);
}

// Заповнення випадаючого списку адрес
void CourseDialog::setAddressList(const QSet<QString>& addresses)
{
    ui->comboBox_Address->clear();
    QStringList list = addresses.values();

    // Фільтрація списку від службових повідомлень
    QStringList cleanList;
    for (const QString& s : list) {
        if (!s.contains("Адреса не потрібна")) {
            cleanList.append(s);
        }
    }

    cleanList.sort();
    ui->comboBox_Address->addItems(cleanList);
}

// Обробка перемикання режиму "Онлайн"
void CourseDialog::on_checkBox_isOnline_toggled(bool checked)
{
    ui->comboBox_Address->setEnabled(!checked);
    ui->label_Address->setEnabled(!checked);

    if (checked) {
        ui->comboBox_Address->setEditText("");
    }
}

// Обробка натискання кнопки "Видалити"
void CourseDialog::onDeleteButtonPressed()
{
    m_bDeleteRequested = true;
    reject();
}

// Перевірка, чи було запитано видалення курсу
bool CourseDialog::isDeleteRequested() const
{
    return m_bDeleteRequested;
}
