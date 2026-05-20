#ifndef SHADER_CLASS_H
#define SHADER_CLASS_H

#include <glad/gl.h>
#include<iostream>
#include<fstream>
#include<sstream>
#include<iostream>
#include<cerrno>

std::string get_file_contents(const char* filename);

class ShaderLib {

public:
	GLuint ID;
	ShaderLib(const char* vertexFile, const char* fragmentFile);

	void Activate();
	void Delete();
};



#endif
