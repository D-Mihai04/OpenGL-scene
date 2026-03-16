#version 410 core

in vec3 fNormal;
in vec4 fPosEye;
in vec2 fTexCoords;


in vec4 fragPosLightSpace;
in vec4 fragPosLightSpaceSpot;
in vec4 fragPosLightSpaceSpot2;


in vec3 fLightDirView;
in vec3 fTableLightPosView;
in vec3 fSpotLightPosView;
in vec3 fSpotLightDirView;
in vec3 fSpotLightPosView2;
in vec3 fSpotLightDirView2;

out vec4 fColor;


uniform sampler2D diffuseTexture;
uniform sampler2D shadowMap;     
uniform sampler2D spotShadowMap;  
uniform sampler2D spotShadowMap2; 


uniform vec3 lightColor;      
uniform vec3 tableLightColor; 

uniform vec3 spotLightColor;
uniform float spotLightCutoff;
uniform float spotLightOuterCutoff;


uniform vec3 spotLightColor2;
uniform float spotLightCutoff2;
uniform float spotLightOuterCutoff2;


uniform float tilingFactor; 
uniform int isLightSource;  


float computeShadowGeneric(vec4 lightPosSpace, sampler2D map, vec3 dirForBias) {
    vec3 normalizedCoords = lightPosSpace.xyz / lightPosSpace.w;
    normalizedCoords = normalizedCoords * 0.5 + 0.5;
    
    
    if (normalizedCoords.z > 1.0f || 
        normalizedCoords.x < 0.0f || normalizedCoords.x > 1.0f || 
        normalizedCoords.y < 0.0f || normalizedCoords.y > 1.0f) 
        return 0.0f;
    
    float closestDepth = texture(map, normalizedCoords.xy).r;
    float currentDepth = normalizedCoords.z;
    
    vec3 normal = normalize(fNormal);
    float bias = max(0.005f * (1.0f - dot(normal, dirForBias)), 0.0005f);
    
    return currentDepth - bias > closestDepth ? 1.0f : 0.0f;
}


vec3 calcSpotLight(vec3 posView, vec3 dirView, vec3 color, float cutInner, float cutOuter, float shadow) {
    vec3 normalEye = normalize(fNormal);
    vec3 viewDir = normalize(-fPosEye.xyz);
    
    vec3 lightVec = posView - fPosEye.xyz;
    float dist = length(lightVec);
    vec3 lightDirN = normalize(lightVec);
    
    
    float theta = dot(lightDirN, normalize(-dirView));
    float epsilon = cutInner - cutOuter;
    float intensity = clamp((theta - cutOuter) / epsilon, 0.0, 1.0);
    
    
    float att = 1.0 / (1.0 + 0.045 * dist + 0.0075 * dist * dist);
    
    
    float diff = max(dot(normalEye, lightDirN), 0.0f);
    vec3 diffuse = diff * color;
    
    
    vec3 halfwayDir = normalize(lightDirN + viewDir);
    float spec = pow(max(dot(normalEye, halfwayDir), 0.0f), 32.0f);
    vec3 specular = 0.5f * spec * color;
    
    return (1.0 - shadow) * (diffuse + specular) * att * intensity;
}


vec3 calcDirLight(float shadow) {
    vec3 normalEye = normalize(fNormal);
    vec3 viewDir = normalize(-fPosEye.xyz);
    vec3 lightDirN = normalize(fLightDirView);
    
    float diff = max(dot(normalEye, lightDirN), 0.0f);
    vec3 diffuse = diff * lightColor;
    
    vec3 halfwayDir = normalize(lightDirN + viewDir);
    float spec = pow(max(dot(normalEye, halfwayDir), 0.0f), 32.0f);
    vec3 specular = 0.5f * spec * lightColor;
    
    return (1.0 - shadow) * (diffuse + specular);
}


vec3 calcPointLight() {
    vec3 normalEye = normalize(fNormal);
    vec3 viewDir = normalize(-fPosEye.xyz);
    
    vec3 lightVec = fTableLightPosView - fPosEye.xyz;
    float dist = length(lightVec);
    vec3 lightDirN = normalize(lightVec);
    float att = 1.0 / (1.0 + 0.14 * dist + 0.07 * dist * dist);
    
    float diff = max(dot(normalEye, lightDirN), 0.0f);
    vec3 diffuse = diff * tableLightColor;
    
    vec3 halfwayDir = normalize(lightDirN + viewDir);
    float spec = pow(max(dot(normalEye, halfwayDir), 0.0f), 32.0f);
    vec3 specular = 0.5f * spec * tableLightColor;
    
    return (diffuse + specular) * att;
}

void main() {
    
    vec2 coords = fTexCoords;
    if (tilingFactor > 0.1) {
        coords = fTexCoords * tilingFactor;
    }
    vec4 texColor = texture(diffuseTexture, coords);

    
    if (isLightSource == 1) {
        vec3 glowColor = texColor.rgb;
        if (length(glowColor) < 0.1) glowColor = vec3(1.0); // Force white if texture missing
        fColor = vec4(glowColor * 1.5, 1.0); 
        return; 
    }

    
    if(texColor.a < 0.1) discard;

    
    float shadowSun = computeShadowGeneric(fragPosLightSpace, shadowMap, normalize(fLightDirView));
    
    vec3 dirToSpot1 = normalize(fSpotLightPosView - fPosEye.xyz);
    float shadowSpot1 = computeShadowGeneric(fragPosLightSpaceSpot, spotShadowMap, dirToSpot1);

    vec3 dirToSpot2 = normalize(fSpotLightPosView2 - fPosEye.xyz);
    float shadowSpot2 = computeShadowGeneric(fragPosLightSpaceSpot2, spotShadowMap2, dirToSpot2);

    
    vec3 ambient = 0.2f * lightColor;
    
    vec3 sunLight = calcDirLight(shadowSun);
    vec3 tableLight = calcPointLight();
    
    vec3 spot1 = calcSpotLight(fSpotLightPosView, fSpotLightDirView, spotLightColor, 
                               spotLightCutoff, spotLightOuterCutoff, shadowSpot1);
                               
    vec3 spot2 = calcSpotLight(fSpotLightPosView2, fSpotLightDirView2, spotLightColor2, 
                               spotLightCutoff2, spotLightOuterCutoff2, shadowSpot2);

   
    vec3 finalLight = ambient + sunLight + tableLight + spot1 + spot2;
    
    fColor = vec4(min(finalLight, 1.0) * texColor.rgb, 1.0f);
}