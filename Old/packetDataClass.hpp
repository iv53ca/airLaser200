/*
*   Этот Файл ещё не доконца оформлен (19.10.20)
*
*
*
*/

#ifndef PACKETDATACLASS_H_INCLUDED
#define PACKETDATACLASS_H_INCLUDED

#include <fstream>
#include <iostream>
#include <tuple>

using namespace std;

//_______Здесь_Был_Демон_По_Имени_Ярик______

template<int End = 0>
std::tuple<> parse(const uint8_t* data) {
    return std::make_tuple();
}

template<typename Type, typename ...Args>
auto parse(const uint8_t* data) {
    Type v = static_cast<const Type*>(static_cast<const void*>(data))[0];
    return std::tuple_cat(std::make_tuple(std::move(v)), parse<Args...>(data + sizeof(Type)));
}

//___________________________________________



union trnsferU //юнион для перевода бинарных данных
{
    uint16_t u16;
    uint32_t u32;
    char ch[4];
};



struct rawPacketData //структура для хранения пакетов лидара
{
    struct
    {
        uint8_t data[42];
    }header; // заголовок, на случай если потребуется

    struct
    {
        uint16_t flag; //флаг начала блока данных (0xffee)
        uint16_t azimut; //азимут блока данных

        struct
        {
            uint16_t distance; //дистанция до точки
            uint8_t calibratedReflectivity; //"мощь" отражённого сигнала
        }DataPoint[32]; //32 точки на блок
    }DataBlock[12]; //12 блоков данных

    uint32_t timestamp; //метка времени пакета
    uint16_t factoryBytes; //информация о пакете (пока не обрабатывпается)
};

//класс для вытаскивания данных из .pcap файла лидара
class rawLidarDataStream
{
public:
    bool notEnd = true;
    const char* fname; //имя файла
    ifstream pcapFile;
    rawLidarDataStream(){}; //не использовать, не сделано!!!
    ~rawLidarDataStream(){pcapFile.close();};
    rawLidarDataStream(const char* filename);
    char* buffer; // буфер в котором хранится ВЕСЬ файл

    int length; //длинна буфера
    int counter = 0; //счётчик байтов в буфере


    void getPacket(rawPacketData &packet); //метод для вытаскивания лидарного пакета точек (игнорирует nmea пакеты)

    void getTime(char* timeData); // метод для вытаскивания даты nmea пакетлов (игнорирует лидар пакеты)



private:
    void init();

};


//не используется
struct lidarXYZ
{
    long long x, y, z;
};

//класс для вытаскивания данных из IE файла
//файл читается по строкам начиная с 25-ой строки
class IEdataStream
{
public:
    ifstream IEFile;
    string input; //нынешняя строка
    string last_input;//строка до нынешней (для динейной интерполяции)


    //все данные строки, в дробном и целом форматах (целый формат не используется)
    //F - float; I - integer;
    double FgpsTime;
    unsigned long long IgpsTime;

    double FUTCTime;
    unsigned long long IUTCTime;

    double FEasting;
    unsigned long long IEasting;

    double FNorthing;
    unsigned long long INorthing;

    double FH_Ell;
    unsigned long long IH_Ell;

    double FRoll;
    long long IRoll;

    double FPitch;
    long long IPitch;

    double FHeading;
    long long IHeading;



    //______ЭТО ОТВРАТИТЕЛЬНО НО Я УЖЕ СЛИШКОМ ДОЛГО РЕШАЮ ЭТУ ЗАДАЧУ, ПОЗЖЕ СТОИТ ПЕРЕДЕЛАТЬ_____
    double last_FgpsTime;
    unsigned long long last_IgpsTime;

    double last_FUTCTime;
    unsigned long long last_IUTCTime;

    double last_FEasting;
    unsigned long long last_IEasting;

    double last_FNorthing;
    unsigned long long last_INorthing;

    double last_FH_Ell;
    unsigned long long last_IH_Ell;

    double last_FRoll;
    long long last_IRoll;

    double last_FPitch;
    long long last_IPitch;

    double last_FHeading;
    long long last_IHeading;



    double interp_FgpsTime;
    unsigned long long interp_IgpsTime;

    double interp_FUTCTime;
    unsigned long long interp_IUTCTime;

    double interp_FEasting;
    unsigned long long interp_IEasting;

    double interp_FNorthing;
    unsigned long long interp_INorthing;

    double interp_FH_Ell;
    unsigned long long interp_IH_Ell;

    double interp_FRoll;
    long long interp_IRoll;

    double interp_FPitch;
    long long interp_IPitch;

    double interp_FHeading;
    long long interp_IHeading;
    //_______


    IEdataStream(){}; //не сделано, не использовыать
    IEdataStream(const char* filename);
    ~IEdataStream(){IEFile.close();};
    void update(); // обновить строку и данные;
    void interp(double timestamp); //проинтерполировать для времени точки



};


#endif // PACKETDATACLASS_H_INCLUDED
