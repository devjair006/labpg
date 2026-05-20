# Configuración de vcpkg (Windows)

## Requisitos
- Visual Studio 2022 con el workload **Desktop development with C++**
- Git instalado

## Instalar vcpkg
1. Clona vcpkg:
   ```
   git clone https://github.com/microsoft/vcpkg.git C:\vcpkg
   ```
2. Inicializa vcpkg:
   ```
   C:\vcpkg\bootstrap-vcpkg.bat
   ```
3. Define la variable de entorno:
   ```
   setx VCPKG_ROOT "C:\vcpkg"
   ```
4. (Opcional) agrega vcpkg al PATH:
   ```
   setx PATH "%PATH%;C:\vcpkg"
   ```
5. Abre una nueva terminal y ejecuta:
   ```
   vcpkg integrate install
   ```

## Abrir el proyecto
1. Abre `PruebaLab.sln` en Visual Studio.
2. Al compilar, vcpkg restaurará automáticamente las dependencias definidas en `vcpkg.json`.
