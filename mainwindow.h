#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMessageBox>
#include <QFileDialog>
#include <QDebug>
#include <QSet>
#include <QListWidgetItem>
#include <QCloseEvent>
#include <QShowEvent>
#include <QComboBox>

#include "clanguageschool.h"
#include "coursedialog.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    // Перевизначення подій для налаштування інтерфейсу та обробки виходу
    void showEvent(QShowEvent *event) override;
    void closeEvent(QCloseEvent *event) override;

private:
    Ui::MainWindow *ui;

    // Основні об'єкти логіки
    CLanguageSchool* m_pSchool;       // Клас-контейнер для даних школи
    CourseDialog* m_pCourseDialog;    // Діалогове вікно для створення/редагування

    // Кеш курсів, що відображаються в таблиці
    QVector<CCourse> m_vCurrentTableCourses;

    // Прапорець незбережених змін
    bool m_bIsDirty;

    // Шлях до поточного відкритого файлу
    QString m_sCurrentFilePath;

    // Змінні для збереження стану сортування
    enum SortType { None, ByPrice, ByLevel };
    SortType m_eLastSortType;
    Qt::SortOrder m_eLastSortOrder;

private slots:
    // Меню "Файл"
    void on_actionLoad_School_triggered();
    void on_actionSave_School_triggered();
    void on_actionSaveAs_School_triggered();
    void on_actionExit_triggered();

    void on_actionImportCourse_triggered();      // Імпорт (з кнопки)
    void on_actionExportCourse_triggered(int row); // Експорт (з контекстного меню)

    // Вкладка "Керування" (Фільтрація та Сортування)
    void on_pb_ShowAll_clicked();         // Скидання фільтрів
    void on_pb_Filter_clicked();          // Застосування фільтрів
    void on_pb_SortByPrice_clicked();     // Сортування за ціною
    void on_pb_SortByLevel_clicked();     // Сортування за рівнем
    void on_pb_CreateCourse_clicked();    // Створення нового курсу

    // Обробка натискання кнопки "Редагувати" в таблиці
    void onTableEditButtonPressed(int nRow);

    // Контекстне меню таблиці (правий клік)
    void on_tableContextMenuRequested(const QPoint &pos);

    // Вкладка "Реєстрація"
    void on_lineEdit_RegName_textChanged(const QString &text);
    void on_comboBox_RegLang_currentIndexChanged(int index);
    void on_comboBox_RegLevel_currentIndexChanged(int index);
    void on_comboBox_RegDetails_currentIndexChanged(int index);
    void on_pb_Register_clicked();

    // Вкладка "Клієнти"
    void on_pb_RefreshClients_clicked();
    void on_listWidget_Clients_itemClicked(QListWidgetItem *item);
    void on_lineEdit_ClientSearch_textChanged(const QString &text);

    // Стартовий діалог (Завантажити або Нова школа)
    void askForInitialAction();

private:
    // Блокування/розблокування інтерфейсу
    void setSchoolLoaded(bool bIsLoaded);

    // Оновлення даних у таблиці
    void updateTableWidget(QVector<CCourse> coursesToShow);

    // Оновлення всіх випадаючих списків (фільтри, реєстрація)
    void updateAllComboBoxes();

    // Допоміжна функція для заповнення QComboBox унікальними значеннями
    void setupComboBox(QComboBox* box, const QSet<QString>& items, bool addEmptyRow);

    // Встановлення статусу Змінено
    void setDirty(bool bDirty);

    // Логіка збереження у файл
    bool saveSchool();
};
#endif // MAINWINDOW_H
