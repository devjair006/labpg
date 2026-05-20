#ifndef MODEL_CLASS_H
#define MODEL_CLASS_H

#include "json.h"
#include <string>
#include <glm/gtc/quaternion.hpp>
#include "Mesh.h"

using json = nlohmann::json;

std::string get_file_contents(const char* filename);

class Model
{
public:
	Model(const char* file);
	Model(const char* file, const char* diffuseTexture, const char* specularTexture);

	void Draw(Shader& shader, Camera& camera, glm::mat4 matrix = glm::mat4(1.0f));

private:
	const char* file;
	std::vector<unsigned char> data;
	json JSON;

	std::vector<Mesh> meshes;
	std::vector<glm::vec3> translationsMeshes;
	std::vector<glm::quat> rotationsMeshes;
	std::vector<glm::vec3> scalesMeshes;
	std::vector<glm::mat4> matricesMeshes;
	std::vector<std::string> loadedTexName;
	std::vector<Texture> loadedTex;
	std::vector<Texture> overrideTextures;
	std::string overrideDiffusePath;
	std::string overrideSpecularPath;
	bool useOverrideTextures = false;

	void loadModel();
	std::vector<unsigned char> getData();
	std::vector<float> getFloats(json accessor);
	std::vector<GLuint> getIndices(json accessor);
	std::vector<Texture> getTextures(unsigned int materialIndex);

	void loadMesh(unsigned int indMesh);
	void traverseNode(unsigned int indNode, glm::mat4 matrix = glm::mat4(1.0f));

	std::vector<Vertex> assembleVertices
	(
		std::vector<glm::vec3> positions,
		std::vector<glm::vec3> normals,
		std::vector<glm::vec2> texUVs
	);
	std::vector<glm::vec2> groupFloatsVec2(std::vector<float> floatVec);
	std::vector<glm::vec3> groupFloatsVec3(std::vector<float> floatVec);
	std::vector<glm::vec4> groupFloatsVec4(std::vector<float> floatVec);
};
#endif
