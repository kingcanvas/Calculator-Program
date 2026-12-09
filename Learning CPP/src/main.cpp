/*
* simple calculator program
*/

/*
* forward declarations for add(), subtract(), ect.
* tells main.cpp that these functions are defined in another file.
* using header files are better then using int variableName(int x, int y);
* in main.cpp because the code is cleaner and easier to read this way, still works the same way tho.
*/
#include "math/add.h"
#include "math/subtract.h"
#include "math/multiply.h"
#include "math/divide.h"

#include <iostream>
#include <string>
#include <GLFW/glfw3.h>
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

/*
* no std:: prefix needed because of the "using namespace std".
*/
using namespace std;

int main()
{
    int choice;
    int x, y;

    /*
	* starts glfw before creating a window. if it fails to start
    * then exit the program.
    */
    if (!glfwInit())
    {
        return 1;
    }

    // opengl version 3.0, glsl 130 so imgui works.
    const char* glsl_version = "#version 130";
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);

    /*
    * creates window, 800x600 px.
    */
    GLFWwindow* window = glfwCreateWindow(800, 600, "Calculator", nullptr, nullptr);
    if (!window)
    {
        // if the window fails to create then it exits the program.
        glfwTerminate();
        return 1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glsl_version);

	// variables for the calculator.
    int selected_op = 1;
    int num1 = 0;
    int num2 = 0;
    string output = "";

    /*
    * keeps the window open, until the user closes it.,
    */
    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        int win_w, win_h;
        glfwGetWindowSize(window, &win_w, &win_h);
        ImGui::SetNextWindowPos(ImVec2(0.0f, 0.0f));
        ImGui::SetNextWindowSize(ImVec2((float)win_w, (float)win_h));

        ImGuiWindowFlags flags =
            ImGuiWindowFlags_NoTitleBar |
            ImGuiWindowFlags_NoResize |
            ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoCollapse;

        ImGui::Begin("Calculator", nullptr, flags);

		// scales the font size based on window width.
        float scale = (float)win_w / 600.0f;
        if (scale < 0.7f) scale = 0.7f;
        if (scale > 1.5f) scale = 1.5f;
        ImGui::SetWindowFontScale(scale);
        ImGui::PushTextWrapPos(0.0f);

        // select add, subtract, multiply or divide.
        if (ImGui::RadioButton("1. Add", selected_op == 1)) { selected_op = 1; }
        if (ImGui::RadioButton("2. Subtract", selected_op == 2)) { selected_op = 2; }
        if (ImGui::RadioButton("3. Multiply", selected_op == 3)) { selected_op = 3; }
        if (ImGui::RadioButton("4. Divide", selected_op == 4)) { selected_op = 4; }
        if (ImGui::Button("5. Exit"))
        {
            // exit message.
            cout << "Exiting!\n";

            ImGui::PopTextWrapPos();
            ImGui::End();
            ImGui_ImplOpenGL3_Shutdown();
            ImGui_ImplGlfw_Shutdown();
            ImGui::DestroyContext();
            glfwDestroyWindow(window);
            glfwTerminate();

            return 0;
        }

        // enter numbers to add, subtract, multiply or divide.
        ImGui::InputInt("Enter first number", &num1);
        ImGui::InputInt("Enter second number", &num2);

        /*
		* base on the user selected function itll calculate base on what they selected/
        */
        if (ImGui::Button("Calculate"))
        {
            choice = selected_op;
            x = num1;
            y = num2;

            // if not 1, 2, 3 or 4 then invalid selection.
            if (choice >= 1 && choice <= 4)
            {
                // breaks out of the loop.
            }
            else
            {
                cout << "Invalid selection\n\n";
                output = "Invalid selection";
            }

            /*
             * base on the users choice do this.
             */
            switch (choice)
            {
                // add
            case 1:
                cout << add(x, y) << "\n";
                output = to_string(add(x, y));
                break;

                // subtract
            case 2:
                cout << subtract(x, y) << "\n";
                output = to_string(subtract(x, y));
                break;

                // multiply
            case 3:
                cout << multiply(x, y) << "\n";
                output = to_string(multiply(x, y));
                break;

                // divide
            case 4:
                if (y == 0)
                {
                    cout << "Cannot divide by zero\n"; // you cant divide by zero idiot.
                    output = "Cannot divide by zero";
                }
                else
                {
                    cout << divide(x, y) << "\n";
                    output = to_string(divide(x, y));
                }
                break;
            }
        }

        /*
        * displays the result.
        */
        if (!output.empty())
        {
            ImGui::Text("Result: %s", output.c_str());
        }

        ImGui::PopTextWrapPos();
        ImGui::End();

        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
    }

    // exit message.
    cout << "\nExiting!\n";


    /*
    * when exiting cleans up the imgui plus glfw,
	* so there is no memory leaks and the program exits cleanly.
    */
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}