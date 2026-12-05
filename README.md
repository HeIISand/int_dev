## 0. Запуск

Поднять все сервисы:
```bash
docker compose up --build
```

Отправить `.cpp`-файл на проверку (или через импорт `postman_collection.json` в Postman):
```bash
curl -X POST http://localhost:8080/submissions -F "student=Иван" -F "assignment=HW-1" -F "file=@main.cpp"
```

Посмотреть сводку по заданию:
```bash
curl http://localhost:8080/assignments/HW-1/reports
```

Визуализация отчётов:
Открыть в браузере:
`http://localhost:8080/assignments/HW-1/view`
---


## 1. Архитектура

Проект разделён на три микросервиса (`file-storing-service/`, `build-service/`, `api-gateway/`). Внутри каждого микросервиса я использовал луковую архитектуру:

`Infrastructure` → `Application` → `Domain_Services` → `Domain`

### Структура сервисов:
* **`file-storing-service/` (Хранение файлов, порт `8081`):**
    * `Domain/`: сущности `Artifact` и `Submission` с проверкой инвариантов в конструкторе.
    * `Domain_Services/`: интерфейсы `IArtifactStorage` и `ISubmissionRepository`.
    * `Application/`: фасад `StorageFacade`.
    * `Infrastructure/`: сохранение файлов на диск `LocalFileStorage`, хранение записей `JsonSubmissionRepository`, HTTP-сервер `StoreHttpServer`.
    * `main.cpp`: сборка зависимостей через `Boost.DI`.
* **`build-service/` (Проверка на сборку и отчёты, порт `8082`):**
    * `Domain/`: сущность отчёта `BuildReport`.
    * `Domain_Services/`: интерфейсы `IArtifactDownloader`, `ICompiler`, `IBuildReportRepository`.
    * `Application/`: фасад `BuildFacade`.
    * `Infrastructure/`: скачивание исходника `HttpArtifactDownloader`, компиляция через `GppCompiler`, хранение отчётов `JsonBuildReportRepository`, HTTP-сервер `BuildHttpServer`.
    * `main.cpp`: сборка зависимостей через `Boost.DI`.
* **`api-gateway/` (Точка входа, порт `8080`):**
    * `Domain/`: модели данных `GatewayModels.h`.
    * `Domain_Services/`: интерфейсы клиентов `IStoreClient` и `IBuildClient`.
    * `Application/`: фасад `GatewayFacade`.
    * `Infrastructure/`: HTTP-клиенты `HttpStoreClient`, `HttpBuildClient` и сервер `GatewayHttpServer`.
    * `main.cpp`: сборка зависимостей через `Boost.DI`.

---


## 2. Как разрезаны ответственности Store / Analyze / Gateway?
* **`file-storing-service` (Store):** принимает файл, сохраняет его, записывает метаданные в `data/submissions.json` и отдаёт текст файла по `artifactId`.
* **`build-service` (Analyze):** по `artifactId` скачивает исходник из `Store`, компилирует его, сохраняет `BuildReport` и отдаёт сводку по заданию.
* **`api-gateway` (Gateway):** единственная точка входа для клиента. Данных не хранит, синхронно вызывает `Store`, затем `Analyze` и перехватывает ошибки при падении сервисов.

## 3. Какой сценарий сдачи end-to-end (пошагово, кто кого вызывает)?
1. Студент отправляет `POST /submissions` (`student`, `assignment`, `file`) в `api-gateway`.
2. `api-gateway` синхронно вызывает `POST /submissions` у `file-storing-service`.
3. `file-storing-service` сохраняет файл на диск и запись в репозиторий, возвращает `201` с `submissionId` и `artifactId`.
4. `api-gateway` синхронно вызывает `POST /analyze` у `build-service`, передавая `submissionId`, `artifactId`, `student` и `assignment`.
5. `build-service` делает `GET /artifacts/{id}/file` в `file-storing-service`, получает код, запускает компилятор, сохраняет `BuildReport` и возвращает его в `api-gateway`.
6. `api-gateway` отдаёт клиенту `201` с данными сдачи и `buildReport`.
7. Для получения аналитики преподаватель вызывает `GET /assignments/{assignment_id}/reports` у `api-gateway`, который синхронно запрашивает сводку и список отчётов у `build-service`.

## 4. Что происходит, если Store или Analyze недоступен?
У всех HTTP-клиентов выставлены таймауты на подключение и чтение, исключения ловятся в `GatewayFacade`:
* **Если упал `file-storing-service`:** `api-gateway` возвращает статус `503` и JSON `{"error": "Сервис хранения файлов (File Storing Service) недоступен."}`.
* **Если `file-storing-service` сработал, но упал `build-service`:** файл уже сохранён в `Store`, а `api-gateway` возвращает `503` с текстом ошибки и данными сохранённой сдачи.
* **Если `build-service` лежит при запросе отчётов преподавателем:** возвращается `503` с сообщением о недоступности сервиса сборки.

## 5. Какой алгоритм «сборки/эвристики» выбрали и почему? 
Я выбрал реальную компиляцию потому что мне было интересно попробавать это реализовать.

---

## 6. Использование ИИ

**Всё, что было взято у ИИ, проверялось и редактировалось.**
* **Работа с HTTP и JSON:** ИИ помог разобраться с библиотеками `cpp-httplib` (`httplib.h`) и `nlohmann/json` (`json.hpp`).
* **Docker и Postman:** ИИ участвовал в написании `Dockerfile`, `docker-compose.yml`. А также консультировал по Postman.
* **Красивый README:** ИИ помог оформить текст в формате md.
* **HTML-страничка с визуализацией отчета**
* **Вопросы по языку С++ и другим инструментам из проекта.**
