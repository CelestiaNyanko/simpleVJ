#version 330 core

// LESS is a branching function where lerp is used to pick between a and b by using c as a step between either 0 or 1 similar to a true boolean value
#define LESS(a, b, c) mix(a, b, step(0.0, c))
 
// smooth absolute value always returns a positive value the second equation 'a' in this case smooths the typical absolute value equation
// 'a' works off some parabola where 'b' is just your V shaped absolute value equation
#define SABS(x, k) LESS((0.5/k)*x*x+k*0.5, abs(x), abs(x)-k)

out vec4 FragColor;

uniform sampler2D _fluidNoise;
uniform samplerCube _sky;
uniform sampler1D _audioPoints;

uniform float bass;
uniform float mid;
uniform float hMid;
uniform float treb;

uniform float delta1;
uniform float delta2;
uniform float delta3;
uniform float delta4;

uniform float _psm = 57;
uniform	float _specK = 1.;
uniform	vec3 _glowCol = vec3(247, 165, 72)/255;
uniform	vec3 _gasRefl = vec3(81, 179, 214)/255;
uniform	vec3 _gasBase = vec3(120, 1, 3)/255;

uniform vec3 _laserCol = vec3(130, 145, 255)/255;
uniform vec3 _lightCol = vec3(86, 82, 196)/255;
uniform vec3 _sceneCol = vec3(79, 79, 79)/255;


uniform	vec3 _maskMultCol = vec3(185, 99, 255)/255;

uniform	float _ifBh = 1.1;
uniform	float _ifMask = 1.1;
uniform	float _ifMultMask = 0.0;
uniform	float _ifSky = 1.1;

in float TIME;
in vec2 res;
in vec3 vertexColor; 
in vec2 UV; // uv coors
in float fRand; // random seed passed into shader

float fTwirl = 2.5;
int layers = 5;

// convert from cartesian to polar coordinates
vec2 toPolar(vec2 v)
{
	return vec2(length(v), atan(v.y, v.x));
}

// convert from polar to cartesian coordinates
vec2 toCartes(vec2 v)
{
	return (v.x) * vec2(cos(v.y), sin(v.y));
}

// twist function that spirals a vector from polar coordinates
vec2 twist(vec2 v, float animator, float zoom)
{
	// you can twist something based on its radius from the center
	vec2 vp = toPolar(v);
	vp.y += vp.x*fTwirl + animator;
	v = toCartes(vp);

	v *= zoom;
	
	return v;
}

mat2 rot2D(float O)
{
	float s = sin(O);
	float c = cos(O);

	return mat2(c, -s, s, c);
}

float sdSphere(vec3 p)
{
	return length(p) - 1.;
}

// for the following sdf functions check out https://iquilezles.org/articles/distfunctions/
// Im not going to attempt to redo all the math myself something something dont reinvent the wheel
// I will however showcase how these scenes get manipulated with audio etc...

float sdRoundBox( vec3 p, vec3 b, float r) // b is bounds r is the rounding radius
{
	vec3 q = abs(p) - b + r;
	return length(max(q, 0.0)) + min(max(q.x,max(q.y, q.z)), 0.0) - r;
}

float sdCylinder( vec3 p, float r, float h )
{
  vec2 d = abs(vec2(length(p.xz),p.y)) - vec2(r,h);
  return min(max(d.x,d.y),0.0) + length(max(d,0.0));
}

float sdOctahedron(vec3 p, float s) //s controls the distance of the points to the origin of the shape
{
	p = abs(p);
	float m = p.x+p.y+p.z-s;

	vec3 q;
	if( 3.0*p.x < m ) { q = p.xyz; }
	else if( 3.0*p.y < m ) { q = p.yzx; }
	else if( 3.0*p.z < m ) { q = p.zxy; }
	else { return m * 0.57735027; }

	float k = clamp(0.5*(q.z-q.y+s), 0.0, s);
	return length(vec3(q.x, q.y-s+k, q.z-k));
}

float sdDeathStar( vec3 p2, float ra, float rb, float d ) 
{
  float a = (ra*ra - rb*rb + d*d)/(2.0*d);
  float b = sqrt(max(ra*ra-a*a,0.0));

  vec2 p = vec2( p2.x, length(p2.yz) );
  if( p.x*b-p.y*a > d*max(b-p.y,0.0) )
    return length(p-vec2(a,b));
  else
    return max( (length(p            )-ra),
               -(length(p-vec2(d,0.0))-rb));
}

//operators check the link above I'm only using smUnion
float opSmoothUnion( float a, float b, float k )
{
  k *= 4.0;
  float h = max(k-abs(a-b),0.0);
  return min(a, b) - h*h*0.25/k;
}

float opMusicDisplacement( float d1, vec3 p)
{
	// displaces geometry based on music..  no its that simple 
	float disp = 0.005 * sin(bass * p.x) * cos(mid * p.y) * cos(bass * p.z);
	return d1 + disp;
}

float map(vec3 p)
{
	// octohedron scene positioning
	vec3 op = p;
	vec3 octPos = vec3(-1.1, 0.75, -0.1);
	op -= octPos;
	op.xy *= rot2D(radians((TIME*8)*(hMid*0.6)));
	op.xz *= rot2D(radians((TIME*12)*(bass*0.6)));

	// deathstar positioning
	vec3 sp = p;
	vec3 dstarPos = vec3(1.4, 0.54, 0.1);
	sp -= dstarPos;
	sp.xz *= rot2D(radians(215.));
	sp.xy *= rot2D(radians(-24.));

	float c = sdRoundBox(p*4, vec3(1.0), radians(12.))/4;
	float f = p.y + (0.8 + hMid*0.4);
	float o = sdOctahedron(op, 0.4);
	float s = sdDeathStar(sp*2, 0.45, 0.25, 0.37)/4; 

	s = opMusicDisplacement(s, p);

	float d = opSmoothUnion(c, f, .4);
	float dsf = opSmoothUnion(s, f, .42);
	d = min(dsf, d);
	d = min(d, o);

	return d;
}

vec3 calcNormal(vec3 p)
{
	// imagine a tetrahedron and taking the derivative of the tetrahedron and the point p at the sdf
	// this difference is able to map out a slope on the point of that sdf and be turned into a normal direction
	// my explanation is over simplified but it gets my understanding where it needs to be
	const float h = 0.0001;
	const vec2 k = vec2(1, -1);
	return normalize ( k.xyy*map( p + k.xyy*h) +
					   k.yyx*map( p + k.yyx*h) +
					   k.yxy*map( p + k.yxy*h) +
					   k.xxx*map( p + k.xxx*h) );
}

void setLaser(vec3 ro, vec3 rd, vec3 lo, vec3 ld, inout float mua, inout float mub, inout float dlr)
{
	// calculate distance between both lines https://www.youtube.com/watch?v=t7vDAe3-PV8
	// d = |((b1 X b2) . (a1 - a2))/|(b1 X b2)||

	dlr = abs((dot(cross(rd, ld), (ro - lo)))/length(cross(rd, ld)));

	// calculate the distance to the closest point to the laser 'mua'
	// using the dots of difference vectors we can get this number https://paulbourke.net/geometry/pointlineplane/

	vec3 P1 = ro;
	vec3 P2 = ro + rd;
	vec3 P3 = lo;
	vec3 P4 = lo + ld;

	// dmnop = (Pm - Pn) . (Po - Pp)
	float d1343 = dot((P1 - P3), (P4 - P3));
	float d4321 = dot((P4 - P3), (P2 - P1));
	float d1321 = dot((P1 - P3), (P2 - P1));
	float d4343 = dot((P4 - P3), (P4 - P3));
	float d2121 = dot((P2 - P1), (P2 - P1));
	
	// closest point of ray to laser
	mua = ((d1343 * d4321) - (d1321 * d4343)) / ((d2121 * d4343) - (d4321 * d4321));
	
	// closest point of laser to ray
	mub = (d1343 + mua * d4321) / d4343;
}

float setLaserLighting(vec3 lo, vec3 ld, vec3 p)
{
	// https://paulbourke.net/geometry/pointlineplane/
	// get the closest point on the laser to the ground where P is
	// calculate the point where the line between both lines is perpendicular
	// Pb = P3 + mub (P4 - P3)
	float dotmu = dot(p - lo, ld);

	vec3 P1 = lo;
	vec3 P2 = lo + ld;

	// contact point of laser to perpendicular line
	vec3 lcp = P1 + dotmu * (P2 - P1);

	return length(p - lcp);
}

float pulse(vec3 p)
{
	// I thought I needed 2 I only needed 1 of these but the point in which the sphere crosses the ray
	// is the point in which light is rendered to create a pulse
	float ps1 = length(p) - 0.85; // pulse spehre 1
	float ps2 = length(p) - 0.85; // pulse sphere 2

	float dp = max(-ps1, ps2);
	return dp;
}

float swirlGas(vec2 v, float a, float z)
{
	// this function twists a UV based on its radius from its center changed by an animator and scaled with a zoom factor
	v = twist(v, a, z);
	float m = length(texture(_fluidNoise, v).x);

	return m;
}

float accretionDisk(vec3 p, float ns, float sz)
{
	vec2 v;
	float pr = length(p);
	float pa = atan(p.z, p.x);
	float dtY; // distance to y level
	float n;

	dtY = (abs(0.0 - p.y));

		
	v = p.xz;
	v *= rot2D(-TIME * (0.5 + bass));
	n = 1 - exp(-1.*swirlGas(v, TIME*(-0.25), 1/1.5)*(sz*7)); // sample the gas from a swirled UV

	// brightness of spiraling arms
	float ab = mix(1.0, pow(0.75 + 0.25*sin(2.0*(pa + pr*fTwirl)), 0.34 + mid/0.987), tanh(1.5*pr));

	//ab += ab * (1 * ab2);

	if ( dtY < (n))
	{
		// use the gas to help build a map of it with a y component over a plane
		// this my friends is what I like to call a bunch of bullshit
		// basically I take my sample as the xz magnitude/density of the gas and then this abs function using the y position to
		// get a smoothed out y density so the size of the gas isnt uniform, the exp is to make sure that outside of a certain radius it doesnt render
		ns += (n * (1 - abs(p.y/0.12))) * exp(-0.063*pow(pr,2));
		ns *= ab;
	}
	return ns;
}

vec4 rayMarchBH(vec3 ro, vec3 rd, float sz, vec3 lt, vec3 ld, int steps)
{
	
	float specComponent;
	vec3 lightDir;
	float diffDot;
	vec3 halfway;
	vec3 gasNorm;
	float nn, nl;

	int i, j;
	int lightMaxSteps = 10;
	float bhMass = .15;
	


	vec3 r2 = rd;

	float t = 0.; // total dist
	float d; // dist to scene
	float dp1 = 0; // dist to pulse
	float dp2 = 0; // dist to pulse
	float dp3 = 0; // dist to pulse
	float dp4 = 0; // dist to pulse
	float d2 = 1;
	vec3 p = ro + rd * t; // march ray from origin in direction
	vec3 p2;
	float ns = 0;
	float ls = 0;
	float pr;

	for (i = 0; i < steps; i++)
	{
		p += rd * sz;

		d = sdSphere(3*p)/3;

		pr = length(p);

		if (abs(0.0 - p.y) < 0.35)
		{
			ls = 0;
			r2 = normalize(lt - p);
			p2 = p + r2 * t; // march ray from origin in direction

			lightDir = r2;

			if (abs(0.0 - p2.y) < 0.35)
			{
				//march second ray towards light
				for (j = 0; j < lightMaxSteps; j++)
				{
					p2 += r2 * (sz);
	
					d2 = sdSphere(3*p2)/3;

					ls = accretionDisk(p2, ls, sz);

					nl += LESS(ls, 0.0, j - 1.);

					if (d2 < 0.0001 || d2 > 100.) break;
				}
			}

			nn = accretionDisk(p, 0, sz);
			ns += nn;

			// calculate lighting directions
			halfway = normalize(r2 - rd); // light ray direction + cam dir (- ray direction)
			// calculate a rough normal using lighting and gas sample to determine how much points towards the camera into the light ray direction and added to
			// the main ray direction towards the camera
			gasNorm = normalize(vec3(-rd + (r2*(nn - nl)))); 
			specComponent += pow(abs(dot(gasNorm, r2) + nn - nl), 256);
			diffDot += abs(dot(gasNorm, lightDir)) * exp(-0.13*pr);

			nl = 0;
		}
		// move the ray towards the black hole
		rd = normalize(rd - (p * sz / pow(d, 2) * bhMass));

		if (d < 0.0001 || d > 100.) break;
	}
		// add all pulse components together making sure they are scaled by delta and psm(pulse magnitude)
		dp1 += pulse(p/max(delta1*_psm, 0.1))*max(delta1*_psm, 0.1);
		dp2 += pulse(p/max(delta2*_psm, 0.1))*max(delta2*_psm, 0.1);
		dp3 += pulse(p/max(delta3*_psm, 0.1))*max(delta3*_psm, 0.1);
		dp4 += pulse(p/max(delta4*_psm, 0.1))*max(delta4*_psm, 0.1);

	vec4 col = LESS(vec4(vec3(0.0), 1.0), texture(_sky, rd), d-0.0001);
	//vec4 col = LESS(vec4((vec3(t*.1 + float(i)*.005) * rd) + 0.5, 1.0), texture(_sky, rd), d-0.001);

	float l = length(p);

	col *= 1 + treb;


	vec3 diffuse = (diffDot/50) * _glowCol;
	
	specComponent /= 100000 - (hMid*99999.9);
	vec3 specular = _specK * (specComponent) * _gasRefl;

	vec3 gasCol = (_gasBase + diffuse + specular)*ns*(1 - ls);
	// add pulse components together
	float pulseK = (4*(exp(dp1 * -1))) + (4*(exp(dp2 * -1))) + (4*(exp(dp3 * -1))) + (4*(exp(dp4 * -1))) *(1 + bass);
	gasCol += _gasRefl*ns*(1 - ls) * pulseK;


	return (col - ns * ls) + vec4(gasCol, ns*(1 - ls));;
}

vec4 rayMarchWeirdScene(vec3 ro, vec3 rd, float steps)
{
	int i;

	vec3 ol = vec3(-0.7, 1.5, 0.2); // laser origin
	vec3 dl = vec3(0.0, -1.0, 0.0); // laser dir
	dl.xy *= rot2D(sin(TIME)/2);
	dl.xz *= rot2D(cos(TIME)/1.34);
	dl = normalize(dl);

	// distance between both lines 
	float dlr;
	
	// closest point of ray to laser
	float mua; 
	
	// closest point of laser to ray
	float mub;

	setLaser(ro, rd, ol, dl, mua, mub, dlr);

	vec3 ol2 = vec3(0.7, 1.5, 0.2); // laser2 origin
	vec3 dl2 = vec3(0.0, -1.0, 0.0); // laser2 dir
	dl2.xy *= rot2D(-sin(TIME)/2);
	dl2.xz *= rot2D(cos(TIME)/2);
	dl2 = normalize(dl2);

	// distance between both lines 
	float dlr2;
	
	// closest point of ray to laser2
	float mua2; 
	
	// closest point of laser2 to ray
	float mub2;

	setLaser(ro, rd, ol2, dl2, mua2, mub2, dlr2);

	float llt = 0.; // laser total dist traveled
	float llt2 = 0.; // laser2 total dist traveled

	vec3 p = vec3(0); // ray pos
	vec3 lp = vec3(0); // laser pos
	vec3 lp2 = vec3(0); // laser2 pos
	float t = 0.; // total distance
	float d = 0.; // current distance
	float d2l = 0.; // laser dist to scene
	float d2l2 = 0.; // laser2 dist to scene

	// march ray
	for (i = 0; i < steps; i++)
	{
		p = ro + rd * t;
		lp = ol + dl * llt;
		lp2 = ol2 + dl2 * llt2;

		d = map(p);
		t += d;

		d2l = map(lp);
		llt += LESS(0.0, d2l, d2l - .0001);

		
		d2l2 = map(lp2);
		llt2 += LESS(0.0, d2l2, d2l2 - .0001);

		if (d < .0001 || d > 100) break;
	}

	vec3 normal = calcNormal(p);

	float lightDiff1 = setLaserLighting(ol, dl, p);
	float lightDiff2 = setLaserLighting(ol2, dl2, p);

	// first laser lighting
	vec3 lightDir1 = normalize(p - (dl- ol));
	float diffDot1 = max(dot(normal, lightDir1), 0.0);
	vec3 diffuse1 = diffDot1 * _lightCol * (1 + mid);

	vec3 halfway1 = normalize(lightDir1 - rd);
	float specComponent1 = pow(max(dot(rd, halfway1), 0.0), 256);
	vec3 specular1 = (_specK + treb) * (specComponent1) * _laserCol;

	vec3 lightCol1 = (diffuse1 + specular1);

	// second laser lighting
	vec3 lightDir2 = normalize(p - (dl2 - ol2));
	float diffDot2 = max(dot(normal, lightDir2), 0.0);
	vec3 diffuse2 = diffDot2 * _lightCol * (1 + mid);

	vec3 halfway2 = normalize(lightDir2 - rd);
	float specComponent2 = pow(max(dot(rd, halfway2), 0.0), 256);
	vec3 specular2 = (_specK + treb) * (specComponent2) * _laserCol;

	vec3 lightCol2 = (diffuse2 + specular2);

	vec4 finCol = clamp(vec4(_sceneCol + lightCol1 + lightCol2, 1.0), vec4(0.0), vec4(1.0));
	finCol = LESS(finCol , vec4(normal * .5 + .5, 1.0), min(lightDiff1 - 0.3, lightDiff2 - 0.3));

	finCol = LESS(finCol, vec4(vec3(0), 1.0), d - 0.0001);

	// this defines where the laser is by finding how similar the distance to the laser is and whether the distance to the nearest point on the laser is not
	// behind an object and thus can be used to check if we intersect the laser
	float ifLaser = min(max(max(dlr - 0.005, mub - llt), max(mua - t, -mua)), max(max(dlr2 - 0.005, mub2 - llt2), max(mua2 - t, -mua2)));

	return LESS(vec4(_laserCol *(1 + treb/1.4), 1.0), finCol, ifLaser);
}

void main()
{
	int steps = 250;

	vec2 rmUV =  -1. + 2. * UV;
	rmUV.x *= res.x/res.y;

	vec3 ro = LESS(vec3(0.0, 1.0, 5.5) ,vec3(0.0, 0.67, 1.5), 1.0 - _ifBh);
	ro.xz *= rot2D(LESS(TIME*0.15, 0.0, 1.0 - _ifBh));
	//ro.xy *= rot2D(1);

	//vec3(-25.0, -1.0, 0.0); // look target

	vec3 lt = vec3(0.0, 0.0, 0.0); // look target
	vec3 wUp = vec3(0.0, 1.0, 0.0); // world up

	// calculate camera directions
	vec3 ld = normalize(lt - ro);
	vec3 cr = normalize(cross(wUp,ld));
	vec3 cUp = normalize(cross(ld, cr));
	vec3 rd = normalize(rmUV.x*cr + rmUV.y*cUp + 1*ld);

	// fixed step size for black hole
	float sz = 0.043;

	vec4 outCol;

	// map the audio points from 1D texture to a Y value
	float wp;
	wp = (texture(_audioPoints, UV.x).r*1.7) * .5 + .5;

	wp = LESS(0.0, 1.0, .002 - abs(UV.y - wp));

	// enter different shaders depending on what values are ticked off
	outCol = LESS(LESS(texture(_sky, rd)*LESS(7.0, 1.0, 1.0 - (_ifMask - _ifMultMask)), rayMarchBH(ro, rd, sz, lt, ld, steps), 1.0 - _ifSky),  rayMarchWeirdScene(ro, rd, steps), 1.0 - _ifBh);

	outCol = LESS(LESS(LESS(outCol, vec4(vec3(0.),1.), 1.0 - _ifMultMask), LESS(outCol + vec4(_maskMultCol, 0.0), outCol, 1.0 - _ifMultMask), wp - 1), outCol, 1.0 - _ifMask);


	FragColor = outCol;
	//FragColor = vec4((normalize(gasBase)* 0.5 + 0.5)*ns*2, 1.0);
	//FragColor = vec4(ns) ;
}