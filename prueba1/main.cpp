//------- Ignore this ----------
#include<filesystem>
namespace fs = std::filesystem;
//------------------------------

#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <assimp/Exporter.hpp>
#include <assimp/Importer.hpp>
#include <assimp/postprocess.h>
#include <assimp/scene.h>
#include <iostream>
#include <string>
#include "Model.h"


const unsigned int width = 800;
const unsigned int height = 800;

namespace
{
	bool ExportModelWithAssimp(const std::string& inputPath, const std::string& outputPath)
	{
		Assimp::Importer importer;
		const aiScene* scene = importer.ReadFile(
			inputPath,
			aiProcess_Triangulate | aiProcess_GenSmoothNormals | aiProcess_JoinIdenticalVertices | aiProcess_FlipUVs
		);

		if (!scene || !scene->mRootNode)
		{
			std::cerr << "Assimp import failed: " << importer.GetErrorString() << std::endl;
			return false;
		}

		Assimp::Exporter exporter;
		aiReturn result = exporter.Export(scene, "gltf2", outputPath);
		if (result != aiReturn_SUCCESS)
		{
			std::cerr << "Assimp export failed: " << exporter.GetErrorString() << std::endl;
			return false;
		}

		return true;
	}

	std::string BuildExportPath(const std::string& inputPath)
	{
		fs::path exportPath = fs::path(inputPath);
		exportPath.replace_filename(exportPath.stem().string() + "_exported.gltf");
		return exportPath.string();
	}
}

int main()
{
	// Initialize GLFW
	glfwInit();

	// Tell GLFW what version of OpenGL we are using 
	// In this case we are using OpenGL 3.3
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	// Tell GLFW we are using the CORE profile
	// So that means we only have the modern functions
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	// Create a GLFWwindow object of 800 by 800 pixels, naming it "Importando un Modelo 3D gltf"
	GLFWwindow* window = glfwCreateWindow(width, height, " Importando un Modelo 3D gltf ", NULL, NULL);
	// Error check if the window fails to create
	if (window == NULL)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}
	// Introduce the window into the current context
	glfwMakeContextCurrent(window);

	//Load GLAD so it configures OpenGL
	if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress))
	{
		std::cout << "Failed to initialize GLAD" << std::endl;
		return -1;
	}
	// Specify the viewport of OpenGL in the Window
	// In this case the viewport goes from x = 0, y = 0, to x = 800, y = 800
	glViewport(0, 0, width, height);





	// Generates Shader object using shaders default.vert and default.frag
	Shader shaderProgram("default.vert", "default.frag");
	
	glm::vec4 lightColor = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);
	glm::vec3 lightPos = glm::vec3(0.5f, 0.5f, 0.5f);
	glm::mat4 lightModel = glm::mat4(1.0f);

	// 1. Primero la movemos a su posici�n final
	lightModel = glm::translate(lightModel, lightPos);

	// 2. Luego la rotamos (ej. 45 grados sobre el eje Y)
	lightModel = glm::rotate(lightModel, glm::radians(0.0f), glm::vec3(0.0f, 1.0f, 0.0f));

	// 3. (Opcional) Luego escalar�amos si fuera necesario
	// lightModel = glm::scale(lightModel, glm::vec3(0.2f));

	shaderProgram.Activate();
	glUniform4f(glGetUniformLocation(shaderProgram.ID, "lightColor"), lightColor.x, lightColor.y, lightColor.z, lightColor.w);
	glUniform3f(glGetUniformLocation(shaderProgram.ID, "lightPos"), lightPos.x, lightPos.y, lightPos.z);





	// Enables the Depth Buffer
	glEnable(GL_DEPTH_TEST);

	// Creates camera object
	Camera camera(width, height, glm::vec3(3.0f, 0.0f, 2.0f));



	// Load in a model
	std::string modelPath = "C:/Users/jahir/Downloads/one_piece_nico_robin/scene.gltf";
	Model model(modelPath.c_str());

	glm::mat4 modelMatrix = glm::mat4(1.0f);

	// 1. PRIMERO LA MOVEMOS (TRCELACIÓN)
	// Valores: mueve (X, Y, Z)
	// Ejemplo: mueve 0.0 en X (centro), -1.0 en Y (más abajo), -2.0 en Z (más lejos de la cámara)
	modelMatrix = glm::translate(modelMatrix, glm::vec3(0.0f, -1.0f, -2.0f));

	// 2. LUEGO LA ROTAMOS
	modelMatrix = glm::rotate(modelMatrix, glm::radians(90.0f), glm::vec3(0.0f, 0.0f, 1.0f));
	
	// 3. (OPCIONAL) SI NECESITAS CAMBIAR SU TAMAÑO
	// modelMatrix = glm::scale(modelMatrix, glm::vec3(0.5f)); // La haría a la mitad de su tamaño

	std::string exportPath = BuildExportPath(modelPath);
	if (ExportModelWithAssimp(modelPath, exportPath))
	{
		std::cout << "Model exported to: " << exportPath << std::endl;
	}

	// Model model("models/bunny/scene.gltf");

	// Main while loop
	while (!glfwWindowShouldClose(window))
	{
		// Specify the color of the background
		glClearColor(0.07f, 0.13f, 0.17f, 1.0f);
		// Clean the back buffer and depth buffer
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		// Handles camera inputs
		camera.Inputs(window);
		// Updates and exports the camera matrix to the Vertex Shader
		camera.updateMatrix(45.0f, 0.1f, 100.0f);

		// Draw a model
		model.Draw(shaderProgram, camera, modelMatrix);

		// Swap the back buffer with the front buffer
		glfwSwapBuffers(window);
		// Take care of all GLFW events
		glfwPollEvents();
	}



	// Delete all the objects we've created
	// Delete window before ending the program
	glfwDestroyWindow(window);
	// Terminate GLFW before ending the program
	glfwTerminate();
	return 0;
}
