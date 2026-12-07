#version 330

uniform sampler2D texture0;
uniform float damageIntensity;

in vec2 fragTexCoord;

out vec4 finalColor;

void main() {
    vec4 color = texture(texture0, fragTexCoord);

    if (damageIntensity > 0.0) {
        finalColor = vec4(
            color.r + (1.0 - color.r) * damageIntensity,
            color.g * (1.0 - damageIntensity),
            color.b * (1.0 - damageIntensity),
            color.a
        );
    } else {
        finalColor = color;
    }
}