#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdlib>
#include <thread>
#include <chrono>


#include <genheap.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <GLFW/glfw3.h>

void ArgsReader(TArgs* args, const int& argc, char* argv[]){
    if(argc == 2){
        std::cout << "Usage: " << argv[0] << " <input> <output> <max_iter> <freq>" << '\n';
        return;
    }

    args->input = nullptr;
    args->output = nullptr;
    args->max_iter = 0;
    args->freq = 0;

    for(int i = 0; i < argc; i++){
        if(strcmp(argv[i], "-i") == 0 || strcmp(argv[i], "--input") == 0){
            if(fopen(argv[i+1], "r") == NULL and i+1 < argc){
                std::cout << "File not found! Check your input file" << '\n';
                return;
            }
            else{
                char* inpt = new char[strlen(argv[i+1])];
                inpt = argv[i+1];
                args->input = inpt;
                i++;
            }
        }
        if(strcmp(argv[i], "-o" ) == 0 || strcmp(argv[i], "--output") == 0){
            if(i+1 < argc){
                char* outpt = new char[strlen(argv[i+1])];
                outpt = argv[i+1];
                args->output = outpt;
                i++;
            }
        }
        if(strcmp(argv[i], "-m") == 0 || strcmp(argv[i], "--max-iter") == 0){
            if(i+1 < argc){
                if (argv[i+1][0] != '-'){
                    args->max_iter = atoi(argv[i+1]);
                }
                i++;
            }
        }
        if(strcmp(argv[i], "-f") == 0 || strcmp(argv[i], "--freq") == 0){
            if(i+1 < argc){
                if (argv[i+1][0] != '-'){
                    args->freq = atoi(argv[i+1]);
                }
                i++;
            }
        }
    }
}

void ArgsPrint(TArgs* args){
    std::cout << "--====={Your Arguments}=====--" << '\n';
    std::cout << "|1| " << "Input: " << args->input << '\n';
    std::cout << "|2| "<< "Output: " << args->output << '\n';
    std::cout << "|3| "<< "Max Iterations: " << args->max_iter << '\n';
    std::cout << "|4| "<< "Frequency: " << args->freq << '\n';
    std::cout << "--==========================--" << '\n';
}

void LoadFonts() {
    ImGuiIO& io = ImGui::GetIO();
    io.Fonts->AddFontFromFileTTF("../bin/fonts/Rubik-VariableFont_wght.ttf", 60.0f);
}

void OpenImage(const char* imagePath){
    std::string command = "xdg-open " + std::string(imagePath);
    system(command.c_str());
}

void CreateGui(TArgs* args){
    if (!glfwInit()) {
        std::cout << "Failed to initialization GLFW!\n";
        return;
    }
    
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);

    GLFWwindow* window = glfwCreateWindow(1380, 765, "Heap Generator", nullptr, nullptr);
    if (!window) {
        std::cout << "Failed to create GLFW window!\n" << std::endl;
        glfwTerminate();
        return;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 130");

    LoadFonts();
    
    const size_t size = 32;
    char inputText1[size] = "test_for_lb3.tsv";
    char inputText2[size] = "./temp";
    char inputText3[size] = "0";
    char inputText4[size] = "0";

    const double FPS = 35.0;
    double targetFrameTime = 1.0 / FPS;
    bool guiEnabled = true;
    bool status = false;
    const ImVec2 smallbuttonSize = ImVec2(75, 65);
    const ImVec2 buttonSize = ImVec2(190, 95);

    while (!glfwWindowShouldClose(window)) {
        if(guiEnabled){
            auto frameStart = std::chrono::high_resolution_clock::now();
            glfwPollEvents();

            ImGui_ImplOpenGL3_NewFrame();
            ImGui_ImplGlfw_NewFrame();
            ImGui::NewFrame();

            int width = 1380, height = 765;
            glfwGetFramebufferSize(window, &width, &height);

            ImGui::SetNextWindowSize(ImVec2((float)width, (float)height), ImGuiCond_Always);
            ImGui::SetNextWindowPos(ImVec2(0, 0), ImGuiCond_Always);
            ImGui::Begin("FullScreen", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);
            
            ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 16.0f);

            ImGui::Dummy(ImVec2(0.0f, 10.0f));
            ImGui::Text("Input File:");
            ImGui::InputText("##input", inputText1, IM_ARRAYSIZE(inputText1));
            ImGui::SameLine();
            if(ImGui::Button("...##input", smallbuttonSize)){
                OpenImage(inputText1);
            }
            
            ImGui::Dummy(ImVec2(0.0f, 10.0f));
            ImGui::Text("Output Path:");
            ImGui::InputText("##output", inputText2, IM_ARRAYSIZE(inputText2));
            ImGui::SameLine();
            if(ImGui::Button("...##output", smallbuttonSize)){
                OpenImage(inputText2);
            }

            ImGui::Dummy(ImVec2(0.0f, 10.0f));
            ImGui::Text("Max Iteration:");
            ImGui::InputText("##maxiteration", inputText3, IM_ARRAYSIZE(inputText1));
            
            ImGui::Dummy(ImVec2(0.0f, 10.0f));
            ImGui::Text("Frequency:");
            ImGui::InputText("##frequency", inputText4, IM_ARRAYSIZE(inputText2));

            ImGui::PopStyleVar();

            ImGui::Dummy(ImVec2(0.0f, 20.0f));
            
            ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 30.0f);
            if (ImGui::Button("Start", buttonSize)) {
                guiEnabled = false;
                status = false;
                args->input = inputText1;
                args->output = inputText2;
                args->max_iter = atoi(inputText3);
                args->freq = atoi(inputText4);

                ArgsPrint(args);
                Generator_of_Heap(args);

                std::string output_filename = "result.bmp";
                if (args->output[strlen(args->output)-1] == '/'){
                    output_filename = (args->output + output_filename);
                }
                else{
                    output_filename = (args->output + ("/" + output_filename));
                }
                guiEnabled = true;
                OpenImage(output_filename.c_str());
                std::cout << "Done!" << '\n';
            }

            ImGui::PopStyleVar();

            ImGui::End();

            ImGui::Render();
            glClearColor(0.45f, 0.55f, 0.60f, 1.00f);
            glClear(GL_COLOR_BUFFER_BIT);
            ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

            glfwSwapBuffers(window);

            auto frameEnd = std::chrono::high_resolution_clock::now();
            std::chrono::duration<double> frameDuration = frameEnd - frameStart;
            double elapsedTime = frameDuration.count();

            if (elapsedTime < targetFrameTime) {
                std::this_thread::sleep_for(std::chrono::duration<double>(targetFrameTime - elapsedTime));
            }
        }
    }
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
}
int main(int argc, char* argv[]) {
    TArgs* args = new TArgs;

    if(argc > 1){
        ArgsReader(args, argc, argv);
        ArgsPrint(args);
        Generator_of_Heap(args);
    } else{
        CreateGui(args);
    }
    return 0;
}