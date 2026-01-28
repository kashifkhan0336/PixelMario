#version 330 core
out vec4 FragColor;
in vec3 ourColor;
in vec2 TexCoord;
//uniform vec4 ourColor; //from cp

uniform sampler2D texture1;

void main(){
	//FragColor = vec4(ourColor, 1.0);
	FragColor = texture(texture1, TexCoord);
}