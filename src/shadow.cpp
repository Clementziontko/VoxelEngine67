#include "shadow.h"




ShadowScene::ShadowScene(const unsigned int SHADOW_WIDTH_c, const unsigned int SHADOW_HEIGHT_c, unsigned int textureNr_c)
:SHADOW_WIDTH(SHADOW_WIDTH_c), SHADOW_HEIGHT(SHADOW_HEIGHT_c), textureNr(textureNr_c)
{
    initialization();

}

ShadowScene::~ShadowScene(){
    if(depthMapTextureID != 0) {
        glDeleteTextures(1, &depthMapTextureID);
    }
    glDeleteBuffers(1, &depthMapFBO);
}

void ShadowScene::initialization(){
    glGenFramebuffers(1, &depthMapFBO);

    glGenTextures(1, &depthMapTextureID);
    glBindTexture(GL_TEXTURE_2D, depthMapTextureID);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT, SHADOW_WIDTH, SHADOW_HEIGHT, 0, GL_DEPTH_COMPONENT, GL_FLOAT, NULL);


    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    float borderColor[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

    glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depthMapTextureID, 0);
    glDrawBuffer(GL_NONE),
    glReadBuffer(GL_NONE);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
    
}

void ShadowScene::getLightEye(const glm::vec3& lightDir, const glm::vec3& camPos){
    lightEye = camPos - (glm::normalize(lightDir) * glm::vec3(1000));
        glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);
    if (glm::abs(glm::dot(glm::normalize(lightDir), up)) > 0.99f) {
        up = glm::vec3(0.0f, 0.0f, 1.0f);
    }
    lightView = glm::lookAt(lightEye, camPos, up);
}

void ShadowScene::updateLightSpaceMatrix(const glm::vec3& lightDir, const glm::vec3& camPos){
    glm::mat4 lightProjection = glm::ortho(-shadowDistance, shadowDistance, -shadowDistance, shadowDistance, nearPlane, farPlane);
  
    lightSpaceMatrix = lightProjection * lightView;

}

void ShadowScene::bindTexture(){
    glActiveTexture(GL_TEXTURE0 + textureNr);
    glBindTexture(GL_TEXTURE_2D, depthMapTextureID);
}

void ShadowScene::bindFBO(){
    glBindFramebuffer(GL_FRAMEBUFFER, depthMapFBO);
}

void ShadowScene::unBindFBO(){
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}
