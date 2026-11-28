#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>


class ShadowScene{
    public:
        ShadowScene(const unsigned int SHADOW_WIDTH_c, const unsigned int SHADOW_HEIGHT_c, unsigned int textureNr_c);
        ~ShadowScene();

        void updateLightSpaceMatrix(const glm::vec3& lightDir, const glm::vec3& camPos);
        void bindFBO();
        void unBindFBO();
        void bindTexture();
        void getLightEye(const glm::vec3& lightDir, const glm::vec3& camPos);
        const glm::mat4& getLSM()const { return lightSpaceMatrix; }



    private:
        unsigned int depthMapFBO, depthMapTextureID, textureNr;
        const unsigned int SHADOW_WIDTH, SHADOW_HEIGHT;
        glm::mat4 lightSpaceMatrix;
        glm::vec3 lightEye;
        glm::mat4 lightView;
        float shadowDistance = 96.0f;
        float nearPlane = 850.0f;
        float farPlane = 1150.0f;    
        
        
        
        void initialization();
        



};