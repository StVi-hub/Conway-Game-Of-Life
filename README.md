# POO-Project

## Project Overview

This project is developed using **CLion**, a powerful IDE by JetBrains for C and C++ development. CLion provides features like code analysis, refactoring, and integrated debugging to enhance productivity. The project uses **CMake** as the build system, fully supported by both CLion and Visual Studio Code. A graphical interface is included using **SFML 2.6.2**. The following instructions guide you on how to set up and run the project in Visual Studio Code, even though it was originally created in CLion.

## Project Structure

The project consists of three main components:

1. **Client Code**  
   This is the core functionality of the project, implementing the main logic and operations.

2. **Unit Tests**  
   A separate C++ file containing multiple unit tests to ensure the correctness and reliability of the client code.

3. **Debug Code**  
   Located in the `debug` folder, this contains the same code as the main client code but includes additional steps and configurations to facilitate debugging if needed.

---

## Using the Code in Visual Studio Code with SFML

To use this code in Visual Studio Code, follow these steps:

1. **Install Visual Studio Code**:
   - Download and install Visual Studio Code from the [official website](https://code.visualstudio.com/).

2. **Install Required Extensions**:
   - Install the following extensions from the Visual Studio Code marketplace:
     - C/C++ (by Microsoft)
     - CMake Tools (by Microsoft)
     - CMake (by twxs)

3. **Clone the Repository**:
   - Open a terminal and clone the repository:
     ```sh
     git clone https://github.com/your-username/your-repository.git
     cd your-repository
     ```

4. **Install SFML 2.6.2**:
   - Download SFML from the [official SFML download page](https://www.sfml-dev.org/download.php).
   - Extract it to a permanent location (e.g., `C:/SFML-2.6.2`).

5. **Configure SFML in `CMakeLists.txt`**:
   - Modify your `CMakeLists.txt` file to point to your SFML installation:
     ```cmake
     include_directories("C:/SFML-2.6.2/include")
     set(SFML_DIR "C:/SFML-2.6.2/lib/cmake/SFML")
     find_package(SFML 2.6.2 COMPONENTS graphics window system REQUIRED)

     target_link_libraries(${PROJECT_NAME} sfml-graphics sfml-window sfml-system)
     ```

   - Optional: Automatically copy SFML DLLs after build:
     ```cmake
     add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
       COMMAND ${CMAKE_COMMAND} -E copy_directory
       "C:/SFML-2.6.2/bin"
       $<TARGET_FILE_DIR:${PROJECT_NAME}>)
     ```

6. **Open the Project in Visual Studio Code**:
   - Open Visual Studio Code and select `File > Open Folder...`.
   - Choose the folder where you cloned the repository.

7. **Configure and Build the Project**:
   - Open the Command Palette (`Ctrl+Shift+P`) and type `CMake: Configure`.
   - Select the appropriate compiler kit.
   - Then run `CMake: Build`.

8. **Run and Debug**:
   - To run the application, open the Command Palette and type `CMake: Run Without Debugging`.
   - To debug, set breakpoints and use `CMake: Debug`.

---

# POO-Project

## Vue d’Ensemble du Projet

Ce projet a été développé avec **CLion**, un IDE puissant de JetBrains pour le développement en C et C++. CLion offre des fonctionnalités comme l’analyse de code, le refactoring et le débogage intégré pour améliorer la productivité. Le projet utilise **CMake** comme système de construction, entièrement pris en charge à la fois par CLion et Visual Studio Code. Une interface graphique est intégrée grâce à **SFML 2.6.2**. Les instructions suivantes vous guideront pour configurer et exécuter le projet dans Visual Studio Code, bien qu’il ait été initialement créé dans CLion.

## Structure du Projet

Le projet est composé de trois parties principales :

1. **Code Client**  
   Il s’agit de la fonctionnalité principale du projet, mettant en œuvre la logique et les opérations principales.

2. **Tests Unitaires**  
   Un fichier C++ séparé contenant plusieurs tests unitaires pour assurer la correction et la fiabilité du code client.

3. **Code de Débogage**  
   Situé dans le dossier `debug`, il contient le même code que le code client principal, avec des configurations supplémentaires pour faciliter le débogage.

---

## Utilisation du Code dans Visual Studio Code avec SFML

Pour utiliser ce code dans Visual Studio Code, suivez ces étapes :

1. **Installer Visual Studio Code** :
   - Téléchargez et installez Visual Studio Code depuis le [site officiel](https://code.visualstudio.com/).

2. **Installer les Extensions Nécessaires** :
   - Installez les extensions suivantes depuis le marketplace :
     - C/C++ (par Microsoft)
     - CMake Tools (par Microsoft)
     - CMake (par twxs)

3. **Cloner le Dépôt** :
   - Ouvrez un terminal et clonez le projet :
     ```sh
     git clone https://github.com/votre-utilisateur/votre-projet.git
     cd votre-projet
     ```

4. **Installer SFML 2.6.2** :
   - Téléchargez SFML depuis le [site officiel](https://www.sfml-dev.org/download.php).
   - Extrayez-le dans un dossier permanent (ex : `C:/SFML-2.6.2`).

5. **Configurer SFML dans `CMakeLists.txt`** :
   - Modifiez le fichier `CMakeLists.txt` pour y intégrer SFML :
     ```cmake
     include_directories("C:/SFML-2.6.2/include")
     set(SFML_DIR "C:/SFML-2.6.2/lib/cmake/SFML")
     find_package(SFML 2.6.2 COMPONENTS graphics window system REQUIRED)

     target_link_libraries(${PROJECT_NAME} sfml-graphics sfml-window sfml-system)
     ```

   - Optionnel : copie automatique des DLLs SFML après la compilation :
     ```cmake
     add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
       COMMAND ${CMAKE_COMMAND} -E copy_directory
       "C:/SFML-2.6.2/bin"
       $<TARGET_FILE_DIR:${PROJECT_NAME}>)
     ```

6. **Ouvrir le Projet dans Visual Studio Code** :
   - Ouvrez Visual Studio Code puis sélectionnez `Fichier > Ouvrir le Dossier...`.
   - Sélectionnez le dossier du projet.

7. **Configurer et Compiler le Projet** :
   - Ouvrez la palette de commandes (`Ctrl+Shift+P`) et tapez `CMake: Configure`.
   - Choisissez un kit de compilation adapté.
   - Ensuite, lancez `CMake: Build`.

8. **Exécuter et Déboguer** :
   - Pour exécuter le programme, tapez `CMake: Run Without Debugging`.
   - Pour déboguer, placez des points d’arrêt puis utilisez `CMake: Debug`.
