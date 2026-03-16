#version 410 core

layout(location=0) in vec3 vPosition;
layout(location=1) in vec3 vNormal;
layout(location=2) in vec2 vTexCoords;


out vec3 fNormal;
out vec4 fPosEye;
out vec2 fTexCoords;

out vec4 fragPosLightSpace;       
out vec4 fragPosLightSpaceSpot;   
out vec4 fragPosLightSpaceSpot2;  

out vec3 fLightDirView;           
out vec3 fTableLightPosView;      
out vec3 fSpotLightPosView;      
out vec3 fSpotLightDirView;       
out vec3 fSpotLightPosView2;      
out vec3 fSpotLightDirView2;      


uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform mat3 normalMatrix;


uniform mat4 lightSpaceTrMatrix;     
uniform mat4 spotLightSpaceTrMatrix;  
uniform mat4 spotLightSpaceTrMatrix2; 


uniform vec3 lightDir;
uniform vec3 tableLightPos;
uniform vec3 spotLightPos;
uniform vec3 spotLightDir;
uniform vec3 spotLightPos2; 
uniform vec3 spotLightDir2;  

void main() {
    
    fPosEye = view * model * vec4(vPosition, 1.0f);
    fNormal = normalize(normalMatrix * vNormal);
    fTexCoords = vTexCoords;

    
    fragPosLightSpace      = lightSpaceTrMatrix      * model * vec4(vPosition, 1.0f);
    fragPosLightSpaceSpot  = spotLightSpaceTrMatrix  * model * vec4(vPosition, 1.0f);
    fragPosLightSpaceSpot2 = spotLightSpaceTrMatrix2 * model * vec4(vPosition, 1.0f);

    
    fLightDirView      = vec3(view * vec4(lightDir, 0.0f));
    fTableLightPosView = vec3(view * vec4(tableLightPos, 1.0f));
    
    
    fSpotLightPosView = vec3(view * vec4(spotLightPos, 1.0f));
    fSpotLightDirView = vec3(view * vec4(spotLightDir, 0.0f));
    
    
    fSpotLightPosView2 = vec3(view * vec4(spotLightPos2, 1.0f));
    fSpotLightDirView2 = vec3(view * vec4(spotLightDir2, 0.0f));

    gl_Position = projection * fPosEye;
}