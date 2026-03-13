#include <SFML/Graphics.hpp>
#define GL_GLEXT_PROTOTYPES 1
#define GL3_PROTOTYPES 1
#include <SFML/OpenGL.hpp>
#include <iostream>
#include <filesystem>


namespace fs = std::filesystem;

int main(int, char**) {
	sf::RenderWindow window = sf::RenderWindow(sf::VideoMode({ 512,512 }), "My Window", sf::Style::Titlebar);

	auto rectShape = sf::RectangleShape({ 512,512 });
	rectShape.setFillColor(sf::Color::Green);
	rectShape.setTextureRect(sf::IntRect({ 0,0 }, { 1,1 }));

	window.setActive(true);
	unsigned int texture;
	glGenTextures(1, &texture);
	glBindTexture(GL_TEXTURE_2D, texture);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	unsigned char data[] = {
		0,0,0,0, //
		0,1,0,0, //
		0,0,1,1, //
		0,0,0,1 //
	};
	glTexImage2D(GL_TEXTURE_2D, 0, GL_R, 4, 4, 0, GL_R, GL_UNSIGNED_BYTE, data);

	float verts[] = {
		-0.5f, -0.5f, 0.0f,
		0.5f, -0.5f, 0.0f,
		0.0f,  0.5f, 0.0f
	};

	unsigned int triangle;
	glGenBuffers(1, &triangle);
	glBindBuffer(GL_ARRAY_BUFFER, triangle);
	glBufferData(triangle, sizeof(verts), verts, GL_STATIC_DRAW);

	const char* vertexShaderSource = "#version 330 core\n"
		"layout (location = 0) in vec3 aPos;\n"
		"void main()\n"
		"{\n"
		"   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
		"}\0";

	const char* fragmentShaderSource = "#version 330 core\n"
		"uniform vec4 color;\n"
		"out vec4 FragColor; \n"
		"void main() {\n"
		"    FragColor = color; \n"
		"}";


	int  success;
	char infoLog[512];

	unsigned int vertexShader;
	vertexShader = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
	glCompileShader(vertexShader);
	glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);

	if (!success)
	{
		glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
		std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
	}

	unsigned int fragmentShader;
	fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
	glCompileShader(fragmentShader);
	glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
	if (!success)
	{
		glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
		std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
	}

	unsigned int shaderProgram = glCreateProgram();
	glAttachShader(shaderProgram, vertexShader);
	glAttachShader(shaderProgram, fragmentShader);
	glLinkProgram(shaderProgram);

	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);

	float r = 0;

	sf::Clock deltaClock;
	while (window.isOpen()) {
		sf::Time dt = deltaClock.restart();
		while (const std::optional event = window.pollEvent()) {
			if (event->is<sf::Event::Closed>())	window.close();
			if (event->is<sf::Event::MouseMoved>()) {
				r += dt.asSeconds();
			}
		}

		glBindBuffer(GL_ARRAY_BUFFER, triangle);
		glBufferData(GL_ARRAY_BUFFER, sizeof(verts), verts, GL_STATIC_DRAW);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
		glEnableVertexAttribArray(0);
		glUseProgram(shaderProgram);

		glUniform4f(0, 0.45f, r, 0.8f, 1);
		if (r > 1)r = 0;
		glBindVertexArray(triangle);
		glDrawArrays(GL_TRIANGLES, 0, 3);

		window.display();
	}

}
