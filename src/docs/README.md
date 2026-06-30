# Frontol Driver

## Описание

Данный проект представляет собой C++ DLL-драйвер, предназначенный для интеграции POS-терминала на Android с Frontol.

Сам драйвер не работает напрямую с платежным терминалом. Он выполняет HTTP-запросы к локальному HTTP-серверу, запущенному на Android-терминале, который уже управляет процессом оплаты.

На текущий момент реализованы две операции:

- KM Payment
- Visa Payment

---

# Общая архитектура

```text
Frontol
    │
    ▼
Driver.dll
    │
    ▼
PaymentService
    │
    ▼
PaymentApi
    │
    ▼
HttpClient
    │
HTTP GET
    │
    ▼
Android POS HTTP Server
    │
    ▼
Платежный терминал
```

---

# Структура проекта

```text
src
│
├── driver
│   ├── Driver.h
│   └── Driver.cpp
│
├── service
│   ├── PaymentService.h
│   └── PaymentService.cpp
│
├── network
│   ├── HttpClient.h
│   ├── HttpClient.cpp
│   ├── PaymentApi.h
│   └── PaymentApi.cpp
│
└── model
    ├── PaymentType.h
    ├── PaymentResponse.h
    └── HttpResponse.h
```

---

# Описание компонентов

## Driver

Является точкой входа DLL.

Экспортирует две функции:

```cpp
extern "C"
const char* KmSale(double amount);

extern "C"
const char* VisaSale(double amount);
```

Именно эти функции должны вызываться стороной Frontol.

Driver:

- вызывает бизнес-логику;
- получает ответ;
- преобразует его в JSON;
- возвращает JSON в виде строки.

---

## PaymentService

Содержит бизнес-логику.

Предоставляет методы:

```cpp
PaymentResponse km(double amount);

PaymentResponse visa(double amount);
```

Данный класс ничего не знает о работе HTTP.

---

## PaymentApi

Формирует HTTP-запросы к Android терминалу.

Для KM:

```
GET /km?amount=...
```

Для Visa:

```
GET /visa?amount=...
```

После получения ответа выполняет:

- разбор JSON;
- преобразование JSON в PaymentResponse.

---

## HttpClient

Низкоуровневый HTTP-клиент.

Использует библиотеку CPR.

Отвечает исключительно за выполнение HTTP-запросов.

Возвращает:

```cpp
struct HttpResponse
{
    int statusCode;
    std::string body;
};
```

---

## PaymentResponse

Модель ответа после выполнения операции.

```cpp
struct PaymentResponse
{
    std::string status;
    std::string message;
};
```

Пример:

```json
{
    "status":"success",
    "message":"Approved"
}
```

или

```json
{
    "status":"failed",
    "message":"Card declined"
}
```

---

## PaymentType

Определяет тип операции.

```cpp
enum class PaymentType
{
    Km,
    Visa
};
```

---

# Последовательность выполнения оплаты

```text
Frontol

↓

Driver.dll

↓

KmSale(amount)

↓

PaymentService

↓

PaymentApi

↓

HttpClient

↓

GET http://127.0.0.1:19089/km?amount=...

↓

Android POS

↓

JSON

↓

PaymentResponse

↓

JSON

↓

Frontol
```

---

# Возвращаемый JSON

DLL всегда возвращает JSON-строку.

Успешная операция:

```json
{
    "status":"success",
    "message":"Approved"
}
```

Ошибка:

```json
{
    "status":"failed",
    "message":"Card declined"
}
```

Формат полностью соответствует ответу Android HTTP сервера.

---

# Требования

Для корректной работы необходимо:

- Windows;
- установленный Android Platform Tools (ADB);
- Android POS подключен по USB;
- на Android терминале запущен HTTP сервер на порту **19089**.

---

# Настройка ADB

Перед использованием драйвера необходимо выполнить команду:

```bash
adb forward tcp:19089 tcp:19089
```

Данная команда создает перенаправление локального TCP-порта Windows на TCP-порт Android устройства.

После выполнения команды драйвер может обращаться к адресу:

```
http://127.0.0.1:19089
```

при этом запросы автоматически будут перенаправлены на Android терминал.

Проверить подключенное устройство можно командой:

```bash
adb devices
```

Если устройство подключено корректно, команда должна вернуть примерно следующий результат:

```text
List of devices attached

R58MXXXXXXXX    device
```

---

# Используемые библиотеки

- CPR — HTTP Client
- libcurl
- nlohmann/json

---

# Поддерживаемые операции

На текущий момент реализованы:

| Операция | Endpoint |
|----------|----------|
| KM Payment | `/km?amount=` |
| Visa Payment | `/visa?amount=` |

