# Raytracer
Истории коммитов нет, потому что проект изначально разрабатывался в рамках курса и не имел собственного репозитория.

### Сборка
1. Перейти в корневую папку проекта
2. Сконфигурировать сборку:

   ```bash
   cmake -B build -DCMAKE_BUILD_TYPE=Release
   ```

3. Собрать проект:

   ```bash
   cmake --build build
   ```

4. Запуск (Linux):
   
   ```bash
   ./build/raytracer
   ```

4. Запуск (Windows):
   
   ```bash
   ./build/raytracer.exe
   ```
