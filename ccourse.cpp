#include "ccourse.h"

// Конструктор за замовчуванням
CCourse::CCourse()
    : m_dPrice(0.0), m_bIsOnline(false)
{
    // Генеруємо унікальний ID
    m_sUUID = QUuid::createUuid().toString();
}

// Конструктор з параметрами
CCourse::CCourse(const QString& sLang, const QString& sLvl, const QString& sTeach,
                 double dPr, bool bOnline, const QString& sAddr, const QString& sUUID)
    : m_sUUID(sUUID),
    m_sAddress(sAddr),
    m_sLanguage(sLang),
    m_sLevel(sLvl),
    m_sTeacher(sTeach),
    m_dPrice(dPr),
    m_bIsOnline(bOnline)
{
    // Якщо ID не передали (новий курс), створюємо його
    if (m_sUUID.isEmpty()) {
        m_sUUID = QUuid::createUuid().toString();
    }
}

// Порівняння курсів за ID
bool CCourse::operator==(const CCourse& other) const
{
    return this->m_sUUID == other.m_sUUID;
}

// Геттери

QString CCourse::getUUID() const
{
    return m_sUUID;
}

QString CCourse::getAddress() const
{
    return m_sAddress;
}

QString CCourse::getLanguage() const
{
    return m_sLanguage;
}

QString CCourse::getLevel() const
{
    return m_sLevel;
}

QString CCourse::getTeacher() const
{
    return m_sTeacher;
}

double CCourse::getPrice() const
{
    return m_dPrice;
}

bool CCourse::isOnline() const
{
    return m_bIsOnline;
}

// Сеттери

void CCourse::setAddress(const QString& sAddress)
{
    m_sAddress = sAddress;
}

void CCourse::setLanguage(const QString& sLanguage)
{
    m_sLanguage = sLanguage;
}

void CCourse::setLevel(const QString& sLevel)
{
    m_sLevel = sLevel;
}

void CCourse::setTeacher(const QString& sTeacher)
{
    m_sTeacher = sTeacher;
}

void CCourse::setOnline(bool bIsOnline)
{
    m_bIsOnline = bIsOnline;
}

void CCourse::setPrice(double dPrice)
{
    // Ціна не може бути від'ємною
    if (dPrice >= 0) {
        m_dPrice = dPrice;
    }
}
// Запис одного курсу
QTextStream& operator<<(QTextStream& out, const CCourse& c)
{
    out << c.m_sUUID << "\n"
        << c.m_sLanguage << "\n"
        << c.m_sLevel << "\n"
        << c.m_sTeacher << "\n"
        << c.m_dPrice << "\n"
        << (c.m_bIsOnline ? 1 : 0) << "\n"
        << c.m_sAddress << "\n";
    return out;
}

// Читання одного курсу
QTextStream& operator>>(QTextStream& in, CCourse& c)
{
    c.m_sUUID = in.readLine();
    c.m_sLanguage = in.readLine();
    c.m_sLevel = in.readLine();
    c.m_sTeacher = in.readLine();

    double price; in >> price;
    c.m_dPrice = price;

    int onlineInt; in >> onlineInt;
    c.m_bIsOnline = (bool)onlineInt;

    in.readLine();
    c.m_sAddress = in.readLine();

    return in;
}

// Вивід інформації в консоль
void CCourse::print() const
{
    qDebug() << "Course:" << m_sLanguage << m_sLevel << "|" << m_sTeacher << "|" << m_dPrice << (m_bIsOnline ? "Online" : "Offline");
}
