# POO-project

Project Information
This project was developed using CLion, an IDE by JetBrains. CLion provides a powerful environment for C and C++ development, including features like code analysis, refactoring, and integrated debugging. The project uses CMake as the build system, which is fully supported by both CLion and Visual Studio Code.  By following the steps below, you can set up and run the project in Visual Studio Code, even though it was originally created in CLion.

**Project Structure**:

The project consists of three main parts:  
-Client Code:  
This is the main codebase for the project, containing the implementation of the core functionality.

-Unit Tests:  
A separate C++ file containing multiple unit tests to ensure the correctness and reliability of the client code.

-Debug Code:

Located in the debug folder, this contains the same code as the main client code but includes additional steps and configurations to facilitate debugging if needed.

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
