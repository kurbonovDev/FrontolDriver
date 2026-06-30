# Интеграция Frontol с Driver.dll

## Назначение

Driver.dll предназначен для взаимодействия Frontol с Android POS терминалом.

DLL самостоятельно выполняет HTTP-запросы к Android POS и возвращает результат операции в формате JSON.

---

# Требования

Для работы необходимо:

- Windows;
- Android Platform Tools (ADB);
- Android POS терминал;
- USB-подключение Android POS к компьютеру;
- запущенный HTTP сервер на Android терминале (порт 19089).

---

# Подготовка

Перед запуском Frontol необходимо выполнить:

```bash
adb forward tcp:19089 tcp:19089
```

Проверить наличие подключенного устройства:

```bash
adb devices
```

Ожидаемый результат:

```text
List of devices attached

R58XXXXXXXX    device
```

---

# Подключение DLL

Подключить Driver.dll любым удобным способом.

DLL экспортирует две функции.

---

# Экспортируемые функции

## KM Payment

```cpp
const char* KmSale(double amount);
```

### Параметры

| Имя | Тип | Описание |
|------|------|----------|
| amount | double | Сумма операции |

### Возвращает

JSON строку.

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

## Visa Payment

```cpp
const char* VisaSale(double amount);
```

### Параметры

| Имя | Тип | Описание |
|------|------|----------|
| amount | double | Сумма операции |

### Возвращает

JSON строку.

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

# Формат ответа

DLL всегда возвращает JSON следующего формата:

```json
{
    "status":"...",
    "message":"..."
}
```

### Поля

| Поле | Тип | Описание |
|------|------|----------|
| status | string | Статус выполнения операции |
| message | string | Описание результата |

---

# Возможные значения status

| Значение | Описание |
|-----------|----------|
| success | Операция выполнена успешно |
| failed | Во время выполнения произошла ошибка |

---

# Пример вызова

```cpp
const char* result = KmSale(150.50);
```

Полученный JSON:

```json
{
    "status":"success",
    "message":"Approved"
}
```

---

# Обработка результата

Рекомендуется выполнить разбор JSON и использовать поле `status` для определения результата операции.

Пример:

```text
status == "success"
```

Операция выполнена успешно.

```text
status == "failed"
```

Операция завершилась ошибкой.

Текст ошибки содержится в поле `message`.

---

# Возможные сообщения

Примеры:

```json
{
    "status":"success",
    "message":"success"
}
```

```json
{
    "status":"failed",
    "message":"Card declined"
}
```

```json
{
    "status":"failed",
    "message":"Timeout"
}
```

```json
{
    "status":"failed",
    "message":"Visa session is not active"
}
```

---

# Поддерживаемые операции

На текущий момент поддерживаются:

- KM Payment
- Visa Payment

В дальнейшем список операций может быть расширен без изменения текущего интерфейса DLL.