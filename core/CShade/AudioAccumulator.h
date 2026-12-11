#pragma once

#ifndef AUDIO_ACCUM_H_
#define AUDIO_ACCUM_H_

#include <mmdeviceapi.h>
#include <Windows.h>
#include <Audioclient.h>
#include <iostream>
#include <deque>
#include <stdexcept>
#include <kiss_fftr.h>
#include "UtilsTRS.hpp"

using namespace cUtils;
using namespace glm;

namespace cAudio
{
	#define REFTIMES_PER_SEC 10000000
	#define REFTIMES_PER_MILISEC 10000

	#define EXIT_ON_ERROR(hres)  if (FAILED(hres)) { exit(); return hr; }
	#define SAFE_RELEASE(punk) if ( (punk) != NULL ) { (punk)->Release(); (punk) = NULL; }

	const CLSID CLSID_MMDeviceEnum = __uuidof(MMDeviceEnumerator);
	const IID IID_MMDeviceEnum = __uuidof(IMMDeviceEnumerator);
	const IID IID_IAudioClient = __uuidof(IAudioClient);
	const IID IID_IAudioCaptureClient = __uuidof(IAudioCaptureClient);
	const CLSID CLSID_MMDeviceEnumerator = __uuidof(MMDeviceEnumerator);
	const IID IID_IMMDeviceEnumerator = __uuidof(IMMDeviceEnumerator);

	enum Frequency
	{
		BASS = 1,
		MIDS,
		HMID,
		HIGH,
		KICK
	};

	class AudioAccumulator
	{
	public:
		AudioAccumulator();
		~AudioAccumulator();

		const int getN() { return N; }
		int sampleAmmount() { return audioSamples.size(); }
		int getChannels() { return pwfx->nChannels; }
		float* getSample() { return outN; }
		float getMagnitude(Frequency f);
		float hann(float dataIn, float index);
		float freqMagnitude(kiss_fft_cpx dataIn);
		float normalizeFrequency(Frequency f, float gain);

		HRESULT initializeData();
		HRESULT setFormat(WAVEFORMATEX* format);
		HRESULT copyData(BYTE *pByte, UINT32 availableFrames);
		HRESULT recordAudio();
		HRESULT exit();

		void grabPackets(HRESULT& hr);
		void freqAnalysis();

	private:
		float kickMag;
		float bassMag;
		float midMag;
		float hMidMag;
		float trebMag;

		kiss_fftr_cfg config;


		std::deque<float> audioSamples;
		WAVEFORMATEX *format;

		// buffer setup
		const int N = 1024;
		const int HOP = 128;
		int bN;

		float *nArray;
		float* outN;
		kiss_fft_cpx* bins;
		float* magBins;


		// WASAPI recording variables
		HRESULT hr;
		REFERENCE_TIME hnsRequestedDuration = REFTIMES_PER_SEC;
		UINT32 bufferFrameCount;
		IMMDeviceEnumerator* pEnumerator = NULL;
		IMMDevice* pDevice = NULL;
		WAVEFORMATEX* pwfx = NULL;
		REFERENCE_TIME hnsActualDuration; 
		UINT32 numFramesAvailable; 
		IAudioClient* pAudioClient = NULL; 
		IAudioCaptureClient* pCaptureClient = NULL; 
		UINT32 packetLength = 0; 
		BYTE* pData; 
		DWORD flags; 
	};
}

#endif