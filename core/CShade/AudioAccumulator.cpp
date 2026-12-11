#include "AudioAccumulator.h"
cAudio::AudioAccumulator::AudioAccumulator()
{
	config = kiss_fftr_alloc(N, 0, NULL, NULL);

	bN = (N / 2) + 1;

	nArray = new float[N];
	outN = new float[N];
	bins = new kiss_fft_cpx[bN];
	magBins = new float[bN];

	hnsRequestedDuration = REFTIMES_PER_SEC;
	pEnumerator = NULL;
	pDevice = NULL;
	pwfx = NULL;
	pAudioClient = NULL;
	pCaptureClient = NULL;
	packetLength = 0;
}

cAudio::AudioAccumulator::~AudioAccumulator()
{
	exit();

	delete[] nArray;
	delete[] bins;
	delete[] magBins;
	delete[] outN;
}

float cAudio::AudioAccumulator::getMagnitude(Frequency f)
{
	switch (f)
	{
	case BASS:
		return bassMag;
	case MIDS:
		return midMag;
	case HMID:
		return hMidMag;
	case HIGH:
		return trebMag;
	case KICK:
		return kickMag;
	default:
		throw std::runtime_error("ERR: FREQ NONEXISTENT");
	}
}

float cAudio::AudioAccumulator::hann(float dataIn, float index)
{
	float mult;
	mult = 0.5f * (1 - cos(2 * PI * (index / N - 1)));

	return mult * dataIn;
}

float cAudio::AudioAccumulator::freqMagnitude(kiss_fft_cpx dataIn)
{
	return sqrt(pow(dataIn.r, 2) + pow(dataIn.i, 2));
}

float cAudio::AudioAccumulator::normalizeFrequency(Frequency f, float gain)
{
	float x, normalized;
	x = getMagnitude(f);
	
	normalized = (1.3f / (1 + exp(-(gain * x - 12) * (log(1.1f) / log(1 + pow(0.97, 4)))))) - 0.22f;

	return clamp(normalized, 0.0f, 1.0f);
}

/* 
*************************/

// windows captures audio for me thank you microsoft
HRESULT cAudio::AudioAccumulator::initializeData()
{
	hr = CoCreateInstance(CLSID_MMDeviceEnumerator, NULL, CLSCTX_ALL, IID_IMMDeviceEnumerator, (void**)&pEnumerator);
	EXIT_ON_ERROR(hr)

		hr = pEnumerator->GetDefaultAudioEndpoint(
			eRender, eConsole, &pDevice);
	EXIT_ON_ERROR(hr)

		hr = pDevice->Activate(
			IID_IAudioClient, CLSCTX_ALL,
			NULL, (void**)&pAudioClient);
	EXIT_ON_ERROR(hr)

		hr = pAudioClient->GetMixFormat(&pwfx);
	EXIT_ON_ERROR(hr)

		hr = pAudioClient->Initialize(AUDCLNT_SHAREMODE_SHARED, AUDCLNT_STREAMFLAGS_LOOPBACK, hnsRequestedDuration, 0, pwfx, NULL);
	EXIT_ON_ERROR(hr)

		// Get the size of the allocated buffer.
		hr = pAudioClient->GetBufferSize(&bufferFrameCount);
	EXIT_ON_ERROR(hr)

		hr = pAudioClient->GetService(
			IID_IAudioCaptureClient,
			(void**)&pCaptureClient);
	EXIT_ON_ERROR(hr)

		// Notify the audio sink which format to use.
		hr = setFormat(pwfx);
	EXIT_ON_ERROR(hr)

		// Calculate the actual duration of the allocated buffer.
		hnsActualDuration = (double)REFTIMES_PER_SEC *
		bufferFrameCount / pwfx->nSamplesPerSec;

	hr = pAudioClient->Start();  // Start recording.
	EXIT_ON_ERROR(hr)

		return hr;
}

/* given a WAVEFORMATEX type set the format for the audio accumulator
*  must be 32BitPerSample format
*************************/
HRESULT cAudio::AudioAccumulator::setFormat(WAVEFORMATEX* format)
{
	// check for null format
	if (format == NULL)
		return HRESULT(E_POINTER);
	// if format not null check for incorrect bits per sample
	if (format->wBitsPerSample != 32)
		return HRESULT(AUDCLNT_E_UNSUPPORTED_FORMAT);
	// only after both checks fall through set the format and return
	this->format = format; 
	return S_OK;
}

/* Copy audio data to accumulator for processing later
*  Given available frames and data it will be pushed into a buffer of samples
**************************************/
HRESULT cAudio::AudioAccumulator::copyData(BYTE* pByte, UINT32 availableFrames)
{
	// here I copy the data into my array as floats which is in the time domain
	if (format == NULL)
		return HRESULT(E_POINTER);

	UINT32 block = format->nBlockAlign; // nBlockAlign is one complete audio sample = (Channels * BitsPersSample)/8 or how many bytes make up a sample
	if (block == 0)
		return HRESULT(E_INVALIDARG);

	UINT64 availableBytes = block * availableFrames;
	UINT64 availableSamples = availableBytes / sizeof(float);

	if (pByte == NULL)
	{
		for (UINT64 i = 0; i < availableSamples; i++)
		{
			audioSamples.push_back(0.0f);
		}
		return S_OK;
	}

	float* sample = reinterpret_cast<float*>(pByte);

	for (UINT64 i = 0; i < availableSamples; i++)
	{
		audioSamples.push_back(*(sample + i));
	}

	return S_OK;
}

void cAudio::AudioAccumulator::grabPackets(HRESULT& hr)
{
	hr = pCaptureClient->GetNextPacketSize(&packetLength);
}

// this runs the recording loop that windows gives me so I can copy the data
HRESULT cAudio::AudioAccumulator::recordAudio()
{
	grabPackets(hr);
	EXIT_ON_ERROR(hr)

	while (packetLength != 0)
	{
		// Get the available data in the shared buffer.
		hr = pCaptureClient->GetBuffer(
			&pData,
			&numFramesAvailable,
			&flags, NULL, NULL);
		EXIT_ON_ERROR(hr)

			if (flags & AUDCLNT_BUFFERFLAGS_SILENT)
			{
				pData = NULL;  // Tell CopyData to write silence.
			}

		// Copy the available capture data to the audio sink.
		hr = copyData(pData, numFramesAvailable);
		EXIT_ON_ERROR(hr)

			hr = pCaptureClient->ReleaseBuffer(numFramesAvailable);
		EXIT_ON_ERROR(hr)

			hr = pCaptureClient->GetNextPacketSize(&packetLength);
		EXIT_ON_ERROR(hr)
	}

	return hr;
}

HRESULT cAudio::AudioAccumulator::exit()
{
	HRESULT hr;
	hr = pAudioClient->Stop();  // Start recording.
	EXIT_ON_ERROR(hr);
	CoTaskMemFree(pwfx);
	SAFE_RELEASE(pEnumerator);
	SAFE_RELEASE(pDevice);
	SAFE_RELEASE(pAudioClient);
	SAFE_RELEASE(pCaptureClient);
	return hr = S_OK;
}

void cAudio::AudioAccumulator::freqAnalysis()
{

	int i, j, channels, binThreshold, kickTopBin, bassTopBin, midTopBin, hMidTopBin, trebTopBin, samplerate;
	float sum;

	kickMag = 0;
	bassMag = 0;
	midMag = 0;
	hMidMag = 0;
	trebMag = 0;
	samplerate = pwfx->nSamplesPerSec;
	// these help me set which parts of the data go into which magnitude
	binThreshold = ceil(40 * bN / samplerate);
	kickTopBin = ceil(100 * bN / samplerate);
	bassTopBin = ceil(250 * bN / samplerate);
	midTopBin = ceil(2000 * bN / samplerate);
	hMidTopBin = ceil(6000 * bN / samplerate);
	trebTopBin = ceil(20000 * bN / samplerate);

	channels = pwfx->nChannels;
	// sum the data across all channels into a singular mono sample that I can use to get the whole of a spectra over a frame
	while ((audioSamples.size() / channels) >= N)
	{
		for (i = 0; i < N * channels; i += channels)
		{
			sum = 0.0f;

			for (j = 0; j < channels; j++)
			{
				sum += audioSamples[i + j];
			}
			sum /= channels;

			outN[i / channels] = sum;
			nArray[i / channels] = hann(sum, (float)i / channels);
		}
		audioSamples.erase(audioSamples.begin(), audioSamples.begin() + (channels * HOP));

		kiss_fftr(config, nArray, bins);

		// sum the data up
		for (i = 0; i < bN; i++)
		{
			try
			{
				magBins[i] = freqMagnitude(bins[i]);
			}
			catch (std::runtime_error& e)
			{
				std::cout << e.what() << std::endl;
			}
			
			if (i >= binThreshold)
			{
				if (i <= kickTopBin)
				{
					kickMag += magBins[i];
				}

				if (i <= bassTopBin)
				{
					bassMag += magBins[i];
				}
				else if (i <= midTopBin)
				{
					midMag += magBins[i];
				}
				else if (i <= hMidTopBin)
				{
					hMidMag += magBins[i];
				}
				else if (i <= trebTopBin)
				{
					trebMag += magBins[i];
				}
			}
		}

		kickMag /= kickTopBin;
		bassMag /= bassTopBin;
		midMag /= midTopBin;
		hMidMag /= hMidTopBin;
		trebMag /= trebTopBin;


		//std::cout << "BASS: " << bassMag << std::endl;
		//std::cout << "MIDS: " << midMag << std::endl;
		//std::cout << "HMIDS: " << hMidMag << std::endl;
		//std::cout << "TREB: " << trebMag << std::endl;
	}

}