float cabsf(float _Complex);
float cargf(float _Complex);
float logf(float);
float _Complex clogf(float _Complex z)
{
  float r;
  float phi;
  r = cabsf(z);
  phi = cargf(z);
  return ((union 
  {
    _Complex float __z;
    float __xy[2];
  }){.__xy = {logf(r), phi}}).__z;
}

