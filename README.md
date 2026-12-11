# simpleVJ

This project is a short work on making a kind of DJ visuals

I have two shader scenes that use audio to manipulate themselves and simple masking based on audio

Feel free to play around with it

Some things are unfinished (such as some uniforms that dont get used)

Final changelogs:

changelogs 11/20 - 12/11/2026

added all libraries and structured project

added test drive in the form of an old homework assignment

restructured WASAPI boilerplate into audio accumulator

all variables live inside of the audioAccum class

boilerplate split into 4 func: exit(), grabPackets(), initializeData(), recordAudio()

added frequency analysis with fft

frequency analysis breaks breaks floating point audio data from multiple channels into mono samples

mono samples fed into fft to get frequency domain bins

bins averaged for their respective frequencies

added hann-window

normalized frequency and magnitude retrieval

configured old project to use audio-link

confirmed audio link worked with gain function

began blackhole shader

got a ray marched skybox to work, black hole renders in center as a sphere that approximates the bending of light

added cube map textures for skybox + noise texture for volumetric clouds

used volumetric clouds to render the spiral into the black hole

uncolored volumetric disk of gas around black hole

function accretionDisk to calculate this

added second scene to shader

added mask based off of audio amplitudes on the time domain

used sdf functions from inigo quilez

Linked black hole shader to audio

Black hole now has pulse controlled by kicks

Black hole lighting controlled by various parts of audio

audio controls the spiral of the blackhole

audio controls second scene

second scene has a shape change based on audio, rotations, scaling

second scene has laser and lighting based on audio

lighting uses math from Paul Bourke to calculate distances between two rays

What ever else I did I dont know how to explain it just look around

I Should Stop using the main branch for everything everywhere all at once



