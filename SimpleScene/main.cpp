#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "shader.h"
#include "camera.h"

#include <iostream>

class Parameter {
public:
	float x, y, z;
	Parameter() :x(0.0f), y(0.0f), z(0.0f) {};
	Parameter(float X, float Y, float Z) :x(X), y(Y), z(Z) {};
};

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
void processInput(GLFWwindow* window);

// 窗口设置
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

// 摄像机设置
Camera camera(glm::vec3(0.0f, 0.3f, 3.3f));
float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool firstMouse = true;

// 时间设置
float deltaTime = 0.0f;
float lastFrame = 0.0f;

// 光照设置
glm::vec3 lightPos(0.0f, 0.75f, 1.65f);
glm::vec3 cubePos(0.0f, 0.3f, 2.0f);

bool drawWindmillFlag = false;
bool fillWindmillFlag = false;
bool rotateWindmillFlag = false;
bool leafColorFlag = false;
bool previousSState = false;
bool previousCState = false;
float pausedAngle = 0.0f; // 添加变量保存暂停时的角度
float pausedFrame = 0.0f; // 添加变量保存暂停时的帧数

int main()
{
	// 初始化并配置glfw
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	// glfw创建窗口
	GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "LearnOpenGL", NULL, NULL);
	if (window == NULL)
	{
		std::cout << "Failed to create GLFW window" << std::endl;
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window);
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
	glfwSetCursorPosCallback(window, mouse_callback);
	glfwSetScrollCallback(window, scroll_callback);

	// 告诉 GLFW 捕获我们的鼠标
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

	// glad：加载所有 OpenGL 函数指针
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
	{
		std::cout << "Failed to initialize GLAD" << std::endl;
		return -1;
	}

	// 配置全局 OpenGL 状态
	glEnable(GL_DEPTH_TEST);

	// 编译shader操作
	Shader lightingShader("lighting.vs", "lighting.fs");
	Shader lightCubeShader("lightcube.vs", "lightcube.fs");

	// 统一设置用到的坐标信息(每一行前三个数字为点的坐标，后三个为法向量)
	float vertices[] = {
		-0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
		 0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
		 0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
		 0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
		-0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,
		-0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,

		-0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
		 0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
		 0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
		 0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
		-0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,
		-0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,

		-0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
		-0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
		-0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
		-0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,
		-0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,
		-0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,

		 0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
		 0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
		 0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
		 0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
		 0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,
		 0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,

		-0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
		 0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,
		 0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
		 0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
		-0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,
		-0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,

		-0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
		 0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,
		 0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
		 0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
		-0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,
		-0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f
	};

	float windmillVertices[] = {
		-0.5f, 0.5f, -0.5f,  0.0f,  0.0f, 1.0f,
		0.0f, 0.5f, -0.5f,  0.0f,  0.0f, 1.0f,
		0.0f, -0.0f, -0.5f,  0.0f,  0.0f, 1.0f,

		0.0f, -0.0f, -0.5f,  0.0f,  0.0f, 1.0f,
		0.0f, 0.5f, -0.5f,  0.0f,  0.0f, 1.0f,
		0.25f, 0.25f, -0.5f,  0.0f,  0.0f, 1.0f,
	};

	//获取各个平面的数据
	//float CeilingVertices[36], FloorVertices[36], LWallVertices[36], RWallVertices[36], FWallVertices[36];
	float RoomVertices[5][36];

	float BoardVertices[36];
	//float FanVertices[0][18], FanVertices[1][18];
	float FanVertices[2][18];

	std::copy(vertices + 180, vertices + 216, RoomVertices[0]);
	std::copy(vertices + 144, vertices + 180, RoomVertices[1]);
	std::copy(vertices + 72, vertices + 108, RoomVertices[2]);
	std::copy(vertices + 108, vertices + 144, RoomVertices[3]);
	std::copy(vertices + 0, vertices + 36, RoomVertices[4]);

	std::copy(vertices + 0, vertices + 36, BoardVertices);
	std::copy(windmillVertices + 0, windmillVertices + 18, FanVertices[0]);
	std::copy(windmillVertices + 18, windmillVertices + 36, FanVertices[1]);


	//unsigned int VBO1, VBO2, VBO3, VBO4, VBO5, VBO6, VBO7, VBO8;
	//unsigned int CeilingVAO, FloorVAO, LWallVAO, RWallVAO, FWallVAO, lightCubeVAO, LLeafVAO, SLeafVAO;
	unsigned int VBO[8], VAO[8];

	//载入天花板的顶点信息 //载入地板的顶点信息 //载入左墙的顶点信息 //载入右墙的顶点信息 //载入前墙的顶点信息
	for (size_t i = 0; i < 5; i++)
	{
		// 生成并绑定VAO
		glGenVertexArrays(1, &VAO[i]);
		glBindVertexArray(VAO[i]);

		// 生成并绑定VBO
		glGenBuffers(1, &VBO[i]);
		glBindBuffer(GL_ARRAY_BUFFER, VBO[i]);

		// 填充顶点数据
		glBufferData(GL_ARRAY_BUFFER, sizeof(RoomVertices[i]), RoomVertices[i], GL_STATIC_DRAW);

		// 配置顶点属性：位置
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
		glEnableVertexAttribArray(0);

		// 配置顶点属性：法向量
		glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
		glEnableVertexAttribArray(1);

		// 解绑VAO和VBO（可选）
		glBindBuffer(GL_ARRAY_BUFFER, 0);
		glBindVertexArray(0);
	}


	// 载入方块灯的顶点信息
	{
		glGenVertexArrays(1, &VAO[5]);
		glBindVertexArray(VAO[5]);

		glGenBuffers(1, &VBO[5]);
		glBindBuffer(GL_ARRAY_BUFFER, VBO[5]);

		glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
		glEnableVertexAttribArray(0);

		// 解绑VAO和VBO（可选，防止意外修改）
		glBindBuffer(GL_ARRAY_BUFFER, 0);
		glBindVertexArray(0);
	}


	//载入大叶片的顶点信息 //载入小叶片的顶点信息
	for (size_t i = 6; i < 8; i++)
	{
		glGenVertexArrays(1, &VAO[i]);
		glBindVertexArray(VAO[i]);

		glGenBuffers(1, &VBO[i]);
		glBindBuffer(GL_ARRAY_BUFFER, VBO[i]);

		glBufferData(GL_ARRAY_BUFFER, sizeof(FanVertices[i - 6]), FanVertices[i - 6], GL_STATIC_DRAW);

		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(0 * sizeof(float)));
		glEnableVertexAttribArray(0);

		glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
		glEnableVertexAttribArray(1);

		glBindBuffer(GL_ARRAY_BUFFER, 0);
		glBindVertexArray(0);
	}

	float angle = 0.0f;
	Parameter para_arr[7][2] = {
		{Parameter(0.5f, 0.5f, 0.5f), Parameter(1.0f, 1.0f, 1.0f)},
		{Parameter(0.5f, 0.5f, 0.5f), Parameter(1.0f, 1.0f, 1.0f)},
		{Parameter(1.0f, 0.0f, 0.31f), Parameter(1.0f, 1.0f, 1.0f)},
		{Parameter(1.0f, 0.5f, 0.31f), Parameter(1.0f, 1.0f, 1.0f)},
		{Parameter(1.0f, 1.0f, 1.0f), Parameter(1.0f, 1.0f, 1.0f)},
		{Parameter(0.55f, 0.27f, 0.07f), Parameter(1.0f, 1.0f, 1.0f)},
		{Parameter(0.1f, 0.1f, 0.1f), Parameter(1.0f, 1.0f, 1.0f)} };
	glm::vec3 vec3_arr[7][2] = {
		{cubePos, glm::vec3(2.0f, 1.0f, 1.0f)},
		{cubePos, glm::vec3(2.0f, 1.0f, 1.0f)},
		{glm::vec3(-0.5f, 0.3f, 2.0f), glm::vec3(1.0f)},
		{glm::vec3(0.5f, 0.3f, 2.0f), glm::vec3(1.0f)},
		{cubePos, glm::vec3(2.0f, 1.0f, 1.0f)},
		{cubePos + glm::vec3(0.0f, 0.0f, -0.001f), glm::vec3(1.3f, 0.8f, 0.0f)},
		{cubePos + glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(1.25f, 0.75f, 0.0f)} }; // 用于保存每个物体的位置和大小
	// 渲染循环
	while (!glfwWindowShouldClose(window))
	{
		// 时间逻辑
		float currentFrame = static_cast<float>(glfwGetTime());
		deltaTime = currentFrame - lastFrame;
		lastFrame = currentFrame;

		// 输入
		processInput(window);

		// 开始渲染
		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		// 确保在设置 Uniforms/Drawing 对象时激活 Shader
		lightingShader.use();
		glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.5f, 100.0f);
		glm::mat4 view = camera.GetViewMatrix();
		glm::mat4 model = glm::mat4(1.0f);

		// 绘制天花板 // 绘制地板 // 绘制左墙 // 绘制右墙 // 绘制前墙
		for (size_t i = 0; i < 5; i++)
		{
			//设置光照参数
			lightingShader.setVec3("objectColor", para_arr[i][0].x, para_arr[i][0].y, para_arr[i][0].z);
			lightingShader.setVec3("lightColor", para_arr[i][1].x, para_arr[i][1].y, para_arr[i][1].z);
			lightingShader.setVec3("lightPos", lightPos);
			lightingShader.setVec3("viewPos", camera.Position);

			// view/projection 变换
			lightingShader.setMat4("projection", projection);
			lightingShader.setMat4("view", view);

			// 世界坐标变换
			model = glm::mat4(1.0f);
			model = glm::translate(model, vec3_arr[i][0]);
			model = glm::scale(model, vec3_arr[i][1]);
			lightingShader.setMat4("model", model);

			// 渲染
			glBindVertexArray(VAO[i]);
			glDrawArrays(GL_TRIANGLES, 0, 36);
		}

		// 绘制棕色边框 // 绘制黑板
		for (size_t i = 5; i < 7; i++)
		{
			//设置光照参数
			lightingShader.setVec3("objectColor", para_arr[i][0].x, para_arr[i][0].y, para_arr[i][0].z);
			lightingShader.setVec3("lightColor", para_arr[i][1].x, para_arr[i][1].y, para_arr[i][1].z);
			lightingShader.setVec3("lightPos", lightPos);
			lightingShader.setVec3("viewPos", camera.Position);

			// view/projection 变换
			lightingShader.setMat4("projection", projection);
			lightingShader.setMat4("view", view);

			// 世界坐标变换
			model = glm::mat4(1.0f);
			model = glm::translate(model, vec3_arr[i][0]);
			model = glm::scale(model, vec3_arr[i][1]);
			lightingShader.setMat4("model", model);

			// 渲染
			glBindVertexArray(VAO[4]);
			glDrawArrays(GL_TRIANGLES, 0, 36);
		}

		// 绘制风车
		if (drawWindmillFlag)
		{
			if (!fillWindmillFlag)
				glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
			if (rotateWindmillFlag)
			{
				angle = pausedAngle - (currentFrame - pausedFrame) * 100.0f; // 使用 pausedFrame 计算相对角度
			}
			else
			{
				pausedAngle = angle; // 保存当前角度
				pausedFrame = currentFrame; // 保存当前帧数
			}
			// 绘制大叶片
			for (int i = 0; i < 4; i++)
			{
				//设置光照参数
				if (!fillWindmillFlag)
					lightingShader.setVec3("objectColor", 1.0f, 1.0f, 1.0f);
				else
				{
					if (leafColorFlag)
						lightingShader.setVec3("objectColor", 1.0f, 0.0f, 0.31f);
					else
						lightingShader.setVec3("objectColor", 0.0f, 0.31f, 1.0f);
					lightingShader.setVec3("lightColor", 1.0f, 1.0f, 1.0f);
					lightingShader.setVec3("lightPos", lightPos);
					lightingShader.setVec3("viewPos", camera.Position);
				}

				// view/projection 变换
				lightingShader.setMat4("projection", projection);
				lightingShader.setMat4("view", view);

				// 世界坐标变换
				model = glm::mat4(1.0f);
				model = glm::translate(model, cubePos + glm::vec3(0.0f, 0.0f, 0.001f));
				model = glm::scale(model, glm::vec3(0.3f, 0.3f, 0.0f));
				model = glm::rotate(model, glm::radians(angle + i * 90.0f), glm::vec3(0.0f, 0.0f, 1.0f));
				lightingShader.setMat4("model", model);

				// 渲染
				glBindVertexArray(VAO[6]);
				glDrawArrays(GL_TRIANGLES, 0, 18);
			}

			// 绘制小叶片
			for (int i = 0; i < 4; i++)
			{
				//设置光照参数
				if (!fillWindmillFlag)
					lightingShader.setVec3("objectColor", 1.0f, 1.0f, 1.0f);
				else
				{
					if (leafColorFlag)
						lightingShader.setVec3("objectColor", 1.0f, 0.5f, 0.31f);
					else
						lightingShader.setVec3("objectColor", 0.5f, 0.31f, 1.0f);
					lightingShader.setVec3("lightColor", 1.0f, 1.0f, 1.0f);
					lightingShader.setVec3("lightPos", lightPos);
					lightingShader.setVec3("viewPos", camera.Position);
				}

				// view/projection 变换
				lightingShader.setMat4("projection", projection);
				lightingShader.setMat4("view", view);

				// 世界坐标变换
				model = glm::mat4(1.0f);
				model = glm::translate(model, cubePos + glm::vec3(0.0f, 0.0f, 0.001f));
				model = glm::scale(model, glm::vec3(0.3f, 0.3f, 0.0f));
				model = glm::rotate(model, glm::radians(angle + i * 90.0f), glm::vec3(0.0f, 0.0f, 1.0f));
				lightingShader.setMat4("model", model);

				// 渲染
				glBindVertexArray(VAO[7]);
				glDrawArrays(GL_TRIANGLES, 0, 18);
			}
			if (!fillWindmillFlag)
				glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
		}

		// 绘制灯方块
		{
			lightCubeShader.use();
			lightCubeShader.setMat4("projection", projection);
			lightCubeShader.setMat4("view", view);
			model = glm::mat4(1.0f);
			model = glm::translate(model, lightPos);
			model = glm::scale(model, glm::vec3(0.1f)); // a smaller cube
			lightCubeShader.setMat4("model", model);

			glBindVertexArray(VAO[5]);
			glDrawArrays(GL_TRIANGLES, 0, 36);
		}

		// glfw：交换缓冲区和轮询 IO 事件（按下/释放键、移动鼠标等）
		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	// （可选）一旦资源超出其用途，就取消分配所有资源：
	for (size_t i = 0; i < 8; i++)
	{
		glDeleteVertexArrays(1, &VAO[1]);
	}
	for (size_t i = 0; i < 8; i++)
	{
		glDeleteBuffers(1, &VBO[i]);
	}

	// glfw：终止，清除所有以前分配的 GLFW 资源。
	glfwTerminate();
	return 0;
}

//查询 GLFW 是否按下/释放了该帧的相关键并做出相应的反应
void processInput(GLFWwindow* window)
{
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(window, true);

	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
		camera.ProcessKeyboard(FORWARD, deltaTime);
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
		camera.ProcessKeyboard(BACKWARD, deltaTime);
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
		camera.ProcessKeyboard(LEFT, deltaTime);
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
		camera.ProcessKeyboard(RIGHT, deltaTime);
	if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS)
		drawWindmillFlag = true;
	if (glfwGetKey(window, GLFW_KEY_C) == GLFW_PRESS)
	{
		if (drawWindmillFlag && !previousCState)
		{
			fillWindmillFlag = true;
			leafColorFlag = !leafColorFlag;
			previousCState = true;
		}
	}
	if (glfwGetKey(window, GLFW_KEY_C) == GLFW_RELEASE)
		previousCState = false;
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
		if (drawWindmillFlag && !previousSState)
		{
			rotateWindmillFlag = !rotateWindmillFlag;
			previousSState = true;
		}
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_RELEASE)
		previousSState = false;
}

// glfw：每当窗口大小发生变化（通过操作系统或用户调整大小）时，此回调函数都会执行
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
	// 确保视区与新的窗口尺寸匹配;请注意，width和height将明显大于 Retina 显示屏上指定的高度
	glViewport(0, 0, width, height);
}


// glfw: 每当鼠标移动时，该回调都会被调用
void mouse_callback(GLFWwindow* window, double xposIn, double yposIn)
{
	float xpos = static_cast<float>(xposIn);
	float ypos = static_cast<float>(yposIn);
	if (firstMouse)
	{
		lastX = xpos;
		lastY = ypos;
		firstMouse = false;
	}

	float xoffset = xpos - lastX;
	float yoffset = lastY - ypos; // 反转，因为 y 坐标从下到上

	lastX = xpos;
	lastY = ypos;

	camera.ProcessMouseMovement(xoffset, yoffset);
}

// glfw:每当鼠标滚轮滚动时，该回调都会被调用
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
	camera.ProcessMouseScroll(static_cast<float>(yoffset));
}