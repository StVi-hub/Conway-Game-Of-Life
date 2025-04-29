# POO-Project

## Project Overview

This project is developed using **CLion**, a powerful IDE by JetBrains for C and C++ development. CLion provides features like code analysis, refactoring, and integrated debugging to enhance productivity. The project uses **CMake** as the build system, fully supported by both CLion and Visual Studio Code. The following instructions guide you on how to set up and run the project in Visual Studio Code, even though it was originally created in CLion.

## Project Structure

The project consists of three main components:

1. **Client Code**  
   This is the core functionality of the project, implementing the main logic and operations.

2. **Unit Tests**  
   A separate C++ file containing multiple unit tests to ensure the correctness and reliability of the client code.

3. **Debug Code**  
   Located in the `debug` folder, this contains the same code as the main client code but includes additional steps and configurations to facilitate debugging if needed.

## Using the Code in Visual Studio Code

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

4. **Open the Project in Visual Studio Code**:
   - Open Visual Studio Code and select `File > Open Folder...`.
   - Choose the folder where you cloned the repository.

5. **Configure CMake**:
   - Open the Command Palette (`Ctrl+Shift+P` or `Cmd+Shift+P` on macOS) and type `CMake: Configure`.
   - Select the appropriate CMake kit for your environment (e.g., GCC, Clang, or MSVC).

6. **Build the Project**:
   - Open the Command Palette again and type `CMake: Build`.
   - This will run the CMake build process and compile the project.

7. **Run and Debug**:
   - To run the application, open the Command Palette and type `CMake: Run Without Debugging`.
   - To debug the application, set breakpoints in your code, then open the Command Palette and type `CMake: Debug`.

---

# POO-Project

## Vue d'Ensemble du Projet

Ce projet a été développé avec **CLion**, un IDE puissant de JetBrains pour le développement en C et C++. CLion offre des fonctionnalités comme l'analyse de code, le refactoring et le débogage intégré pour améliorer la productivité. Le projet utilise **CMake** comme système de construction, entièrement pris en charge à la fois par CLion et Visual Studio Code. Les instructions suivantes vous guideront pour configurer et exécuter le projet dans Visual Studio Code, bien qu'il ait été initialement créé dans CLion.

## Structure du Projet

Le projet est composé de trois parties principales :

1. **Code Client**  
   Il s'agit de la fonctionnalité principale du projet, mettant en œuvre la logique et les opérations principales.

2. **Tests Unitaires**  
   Un fichier C++ séparé contenant plusieurs tests unitaires pour assurer la correction et la fiabilité du code client.

3. **Code de Débogage**  
   Situé dans le dossier `debug`, il contient le même code que le code principal du client, mais avec des étapes et des configurations supplémentaires pour faciliter le débogage si nécessaire.

## Utilisation du Code dans Visual Studio Code

Pour utiliser ce code dans Visual Studio Code, suivez ces étapes :

1. **Installer Visual Studio Code** :
   - Téléchargez et installez Visual Studio Code depuis le [site officiel](https://code.visualstudio.com/).

2. **Installer les Extensions Nécessaires** :
   - Installez les extensions suivantes depuis le marché Visual Studio Code :
     - C/C++ (par Microsoft)
     - CMake Tools (par Microsoft)
     - CMake (par twxs)

3. **Cloner le Répertoire** :
   - Ouvrez un terminal et clonez le répertoire :
     ```sh
     git clone https://github.com/your-username/your-repository.git
     cd your-repository
     ```

4. **Ouvrir le Projet dans Visual Studio Code** :
   - Ouvrez Visual Studio Code et sélectionnez `Fichier > Ouvrir le Dossier...`.
   - Choisissez le dossier où vous avez cloné le répertoire.

5. **Configurer CMake** :
   - Ouvrez la palette de commandes (`Ctrl+Shift+P` ou `Cmd+Shift+P` sur macOS) et tapez `CMake: Configure`.
   - Sélectionnez le kit CMake approprié pour votre environnement (par exemple, GCC, Clang ou MSVC).

6. **Construire le Projet** :
   - Ouvrez à nouveau la palette de commandes et tapez `CMake: Build`.
   - Cela lancera le processus de construction CMake et compilera le projet.

7. **Exécuter et Déboguer** :
   - Pour exécuter l'application, ouvrez la palette de commandes et tapez `CMake: Run Without Debugging`.
   - Pour déboguer l'application, placez des points d'arrêt dans votre code, puis ouvrez la palette de commandes et tapez `CMake: Debug`.

