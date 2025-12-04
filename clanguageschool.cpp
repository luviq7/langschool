#include "clanguageschool.h"
#include <QDebug>
#include <QMessageBox>

// Конструктор за замовчуванням
CLanguageSchool::CLanguageSchool()
{
    // Поля ініціалізуються автоматично
}

// Конструктор з адресами
CLanguageSchool::CLanguageSchool(const QSet<QString>& vAddrs)
    : m_vAddresses(vAddrs)
{
}

// Конструктор копій (копіює всі дані з іншого об'єкта)
CLanguageSchool::CLanguageSchool(const CLanguageSchool& other)
    : m_vCourses(other.m_vCourses),
    m_vAddresses(other.m_vAddresses),
    m_mClientRegistrations(other.m_mClientRegistrations)
{
}

// Запис у файл (перевантаження оператора <<)
QTextStream& operator<<(QTextStream& out, const CLanguageSchool& school)
{
    // Пишемо заголовок для перевірки формату
    out << "LANGUAGE_SCHOOL_DATA" << "\n";

    // Зберігаємо адреси
    out << school.m_vAddresses.size() << "\n";
    for (const QString& addr : school.m_vAddresses) {
        out << addr << "\n";
    }

    // Зберігаємо курси
    out << school.m_vCourses.size() << "\n";
    for (const CCourse& course : school.m_vCourses) {
        out << course.getUUID() << "\n"
            << course.getLanguage() << "\n"
            << course.getLevel() << "\n"
            << course.getTeacher() << "\n"
            << course.getPrice() << "\n"
            << (course.isOnline() ? 1 : 0) << "\n"
            << course.getAddress() << "\n";
    }

    // Зберігаємо клієнтів
    out << school.m_mClientRegistrations.size() << "\n";
    auto it = school.m_mClientRegistrations.begin();
    while (it != school.m_mClientRegistrations.end()) {
        out << it.key() << "\n";
        out << it.value().size() << "\n";
        for (const QString& id : it.value()) {
            out << id << "\n";
        }
        ++it;
    }
    return out;
}

// Читання з файлу (перевантаження оператора >>)
QTextStream& operator>>(QTextStream& in, CLanguageSchool& school)
{
    // Читаємо заголовок
    QString header = in.readLine();

    // Перевірка формату файлу
    if (header != "LANGUAGE_SCHOOL_DATA") {
        in.setStatus(QTextStream::ReadCorruptData);
        return in;
    }

    // Очищуємо старі дані
    school.m_vAddresses.clear();
    school.m_vCourses.clear();
    school.m_mClientRegistrations.clear();

    int count;
    QString line;

    // Завантажуємо адреси
    in >> count;
    in.readLine(); // Пропускаємо перехід на новий рядок
    for (int i = 0; i < count; ++i) {
        line = in.readLine();
        school.m_vAddresses.insert(line);
    }

    // Завантажуємо курси
    in >> count;
    in.readLine();
    for (int i = 0; i < count; ++i) {
        QString uuid = in.readLine();
        QString lang = in.readLine();
        QString lvl  = in.readLine();
        QString tech = in.readLine();

        double price;
        in >> price;

        int onlineInt;
        in >> onlineInt;
        in.readLine();

        QString addr = in.readLine();

        CCourse c(lang, lvl, tech, price, (bool)onlineInt, addr, uuid);
        school.m_vCourses.append(c);
    }

    // Завантажуємо клієнтів
    in >> count;
    in.readLine();
    for (int i = 0; i < count; ++i) {
        QString name = in.readLine();

        int coursesCount;
        in >> coursesCount;
        in.readLine();

        QSet<QString> ids;
        for (int j = 0; j < coursesCount; ++j) {
            ids.insert(in.readLine());
        }
        school.m_mClientRegistrations.insert(name, ids);
    }
    return in;
}

// Додавання нового курсу
void CLanguageSchool::addCourse(const CCourse& course)
{
    m_vCourses.append(course);
}

// Оновлення існуючого курсу
void CLanguageSchool::updateCourse(const QString& sUUID, const CCourse& newCourseData)
{
    for (int i = 0; i < m_vCourses.size(); ++i) {
        if (m_vCourses[i].getUUID() == sUUID) {
            m_vCourses[i] = newCourseData;
            return;
        }
    }
}

// Видалення курсу
void CLanguageSchool::deleteCourse(const QString& sUUID)
{
    // Видаляємо зі списку курсів
    for (int i = 0; i < m_vCourses.size(); ++i) {
        if (m_vCourses[i].getUUID() == sUUID) {
            m_vCourses.removeAt(i);
            break;
        }
    }

    // Видаляємо зі списків клієнтів (щоб не було "битих" посилань)
    auto it = m_mClientRegistrations.begin();
    while (it != m_mClientRegistrations.end()) {
        it.value().remove(sUUID);
        ++it;
    }
}

// Пошук курсу за ID
CCourse* CLanguageSchool::findCourseByUUID(const QString& sUUID)
{
    for (int i = 0; i < m_vCourses.size(); ++i) {
        if (m_vCourses[i].getUUID() == sUUID) {
            return &m_vCourses[i];
        }
    }
    return nullptr;
}

// Отримати всі курси
QVector<CCourse> CLanguageSchool::getAllCourses() const
{
    return m_vCourses;
}

// Фільтрація курсів за критеріями
QVector<CCourse> CLanguageSchool::getFilteredCourses(const QString& sLang, const QString& sLevel, const QString& sTeacher,
                                                     bool bShowOnline, bool bShowOffline, double dMaxPrice)
{
    QVector<CCourse> result;
    for (const CCourse& c : m_vCourses) {
        // Перевіряємо умови. Якщо не підходить - пропускаємо (continue)
        if (!sLang.isEmpty() && c.getLanguage() != sLang) continue;
        if (!sLevel.isEmpty() && c.getLevel() != sLevel) continue;
        if (!sTeacher.isEmpty() && c.getTeacher() != sTeacher) continue;
        if (dMaxPrice > 0.0 && c.getPrice() > dMaxPrice) continue;

        // Перевірка типу курсу (онлайн/офлайн)
        bool isOnline = c.isOnline();
        if (isOnline && !bShowOnline) continue;
        if (!isOnline && !bShowOffline) continue;

        result.append(c);
    }
    return result;
}

// Сортування за ціною (метод вставки)
void CLanguageSchool::sortByPrice(Qt::SortOrder order)
{
    int n = m_vCourses.size();
    for (int i = 1; i < n; ++i) {
        CCourse key = m_vCourses[i];
        int j = i - 1;

        while (j >= 0) {
            bool condition;
            if (order == Qt::AscendingOrder)
                condition = (m_vCourses[j].getPrice() > key.getPrice());
            else
                condition = (m_vCourses[j].getPrice() < key.getPrice());

            if (condition) {
                m_vCourses[j + 1] = m_vCourses[j];
                j = j - 1;
            } else {
                break;
            }
        }
        m_vCourses[j + 1] = key;
    }
}

// Сортування за рівнем (метод вставки)
void CLanguageSchool::sortByLevel(Qt::SortOrder order)
{
    int n = m_vCourses.size();
    for (int i = 1; i < n; ++i) {
        CCourse key = m_vCourses[i];
        int j = i - 1;

        while (j >= 0) {
            bool condition;
            if (order == Qt::AscendingOrder)
                condition = (m_vCourses[j].getLevel() > key.getLevel());
            else
                condition = (m_vCourses[j].getLevel() < key.getLevel());

            if (condition) {
                m_vCourses[j + 1] = m_vCourses[j];
                j = j - 1;
            } else {
                break;
            }
        }
        m_vCourses[j + 1] = key;
    }
}

// Додавання нової адреси
void CLanguageSchool::addAddress(const QString& sAddress)
{
    if (!sAddress.isEmpty()) {
        m_vAddresses.insert(sAddress);
    }
}

// Отримати список всіх унікальних адрес
QSet<QString> CLanguageSchool::getAllAddresses() const
{
    return m_vAddresses;
}

// Реєстрація клієнта на курс
bool CLanguageSchool::registerUserForCourse(const QString& sClientName, const QString& sCourseUUID)
{
    // Перевіряємо, чи такий клієнт вже існує
    bool isExistingClient = m_mClientRegistrations.contains(sClientName);

    if (isExistingClient) {
        // Перевіряємо, чи клієнт вже записаний на цей конкретний курс
        if (m_mClientRegistrations[sClientName].contains(sCourseUUID)) {
            QMessageBox::warning(nullptr, "Помилка", "Цей клієнт вже записаний на цей курс!");
            return false;
        }

        // Логіка акції для постійних клієнтів
        int count = m_mClientRegistrations[sClientName].size();
        QMessageBox::information(nullptr, "Акція!",
                                 QString("Це вже %1-й курс для клієнта %2!\nЗробіть йому знижку.").arg(count + 1).arg(sClientName));
    }

    // Додаємо курс у список клієнта
    m_mClientRegistrations[sClientName].insert(sCourseUUID);

    return !isExistingClient;
}

// Отримати список всіх клієнтів
QStringList CLanguageSchool::getAllClients() const
{
    return m_mClientRegistrations.keys();
}

// Отримати курси конкретного клієнта
QVector<CCourse> CLanguageSchool::getCoursesForClient(const QString& sClientName) const
{
    QVector<CCourse> list;
    if (!m_mClientRegistrations.contains(sClientName)) {
            return list;
    }
    const QSet<QString>& ids = m_mClientRegistrations[sClientName];

    // Шукаємо курси за їхніми ID
    for (const CCourse& c : m_vCourses) {
        if (ids.contains(c.getUUID())) {
            list.append(c);
        }
    }
    return list;
}
