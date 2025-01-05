#version 330

in vec3 fN; // interpolated normal
in vec3 fE; // direction to viewer
in vec3 fL; // direction to light

out vec4  fColor;

void
main()
{
    //fColor = ambient + diffuse + specular;
    //fColor.a = 1.0;
    fColor = vec4( 1.0, 0.0, 0.0, 1.0 );
}
