uniform sampler2D texture;
uniform float bytemap[25];

int getIdAt(vec2 pos) {
    int x = int(floor(pos.x * 5.0));
    int y = int(floor(pos.y * 5.0));
    return int(bytemap[x + y * 5]);
}

vec2 getOffset(int to) {
    if(to == 0) return vec2(0.0,0.0);
    if(to == 1) return vec2(0.5,0.0);
    if(to == 2) return vec2(0.0,0.5);
    if(to == 3) return vec2(0.5,0.5);

    return vec2(0.0,0.0);
}

void main() {
    vec2 position = vec2(gl_TexCoord[0].x - floor(gl_TexCoord[0].x * 5.0) / 5.0,  gl_TexCoord[0].y - floor(gl_TexCoord[0].y * 5.0) / 5.0) * 2.0;
    int id = getIdAt(gl_TexCoord[0].xy);
    gl_FragColor = texture2D(texture, position + getOffset(id));
}