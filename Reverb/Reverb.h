/*
	==============================================================================
	This file is part of Tal-Reverb by Patrick Kunz.

	Copyright(c) 2005-2009 Patrick Kunz, TAL
	Togu Audio Line, Inc.
	http://kunz.corrupt.ch

	This file may be licensed under the terms of of the
	GNU General Public License Version 2 (the ``GPL'').

	Software distributed under the License is distributed
	on an ``AS IS'' basis, WITHOUT WARRANTY OF ANY KIND, either
	express or implied. See the GPL for the specific language
	governing rights and limitations.

	You should have received a copy of the GPL along with this
	program. If not, go to http://www.gnu.org/licenses/gpl.html
	or write to the Free Software Foundation, Inc.,  
	51 Franklin Street, Fifth Floor, Boston, MA 02110-1301, USA.
	==============================================================================
 */

#if !defined(__Reverb_h)
#define __Reverb_h

#include "AllPassFilter.h"
#include "CombFilter.h"
#include "Filter.h"
#include "AudioUtils.h"

class Reverb
{
private:
	static const int DELAY_LINES_COMB = 4;
	static const int DELAY_LINES_ALLPASS = 5;

	static const int MAX_PRE_DELAY_MS = 500;
	float* reflectionGains;
	float* reflectionDelays;

	CombFilter *combFiltersPreDelayL;
	CombFilter *combFiltersPreDelayR;

	CombFilter **combFiltersL;
	CombFilter **combFiltersR;

	AllPassFilter **allPassFiltersL;
	AllPassFilter **allPassFiltersR;

	AllPassFilter *preAllPassFilterL;
	AllPassFilter *preAllPassFilterR;

	AllPassFilter *postAllPassFilterL;
	AllPassFilter *postAllPassFilterR;

    Filter *filterLowCutL;
    Filter *filterHighCutL;
    Filter *filterLowCutR;
    Filter *filterHighCutR;

	float decayTime;
	float preDelayTime;
	bool stereoMode;
	float modulationIntensity;

    float highCutL;
    float lowCutL;
    float highCutR;
    float lowCutR;

	AudioUtils audioUtils;

public:
	Reverb(int sampleRate)
	{
		createDelaysAndCoefficients(DELAY_LINES_COMB + DELAY_LINES_ALLPASS, 82.0f);

		combFiltersPreDelayL = new CombFilter((float)MAX_PRE_DELAY_MS, 0.0f, sampleRate);
		combFiltersPreDelayR = new CombFilter((float)MAX_PRE_DELAY_MS, 0.0f, sampleRate);

		combFiltersL = new CombFilter *[DELAY_LINES_COMB];
		combFiltersR = new CombFilter *[DELAY_LINES_COMB];

		float stereoSpreadValue = 0.008f;
		float stereoSpreadSign = 1.0f;
		for (int i = 0; i < DELAY_LINES_COMB; i++)
		{
			float stereoSpreadFactor = 1.0f + stereoSpreadValue;
			if (stereoSpreadSign > 0.0f)
			{
				combFiltersL[i] = new CombFilter(reflectionDelays[i] * stereoSpreadFactor, reflectionGains[i], sampleRate);
				combFiltersR[i] = new CombFilter(reflectionDelays[i], reflectionGains[i], sampleRate);
			}
			else
			{
				combFiltersL[i] = new CombFilter(reflectionDelays[i], reflectionGains[i], sampleRate);
				combFiltersR[i] = new CombFilter(reflectionDelays[i] * stereoSpreadFactor, reflectionGains[i], sampleRate);
			}
			stereoSpreadSign *= -1.0f;
		}
		preAllPassFilterL = new AllPassFilter(14.0f,  0.68f, sampleRate);
		preAllPassFilterR = new AllPassFilter(15.0f,  0.68f, sampleRate);

		postAllPassFilterL = new AllPassFilter(40.0f,  0.68f, sampleRate);
		postAllPassFilterR = new AllPassFilter(38.0f,  0.68f, sampleRate);
 
		allPassFiltersL = new AllPassFilter *[DELAY_LINES_ALLPASS];
		allPassFiltersR = new AllPassFilter *[DELAY_LINES_ALLPASS];
		for (int i = 0; i < DELAY_LINES_ALLPASS; i++)
		{
			allPassFiltersL[i] = new AllPassFilter(reflectionDelays[i + DELAY_LINES_COMB - 1] * 0.105f,  0.68f, sampleRate);
			allPassFiltersR[i] = new AllPassFilter(reflectionDelays[i + DELAY_LINES_COMB - 1] * 0.1f,  0.68f, sampleRate);
		}

        this->filterLowCutL = new Filter(sampleRate);
        this->filterHighCutL = new Filter(sampleRate);
        this->filterLowCutR = new Filter(sampleRate);
        this->filterHighCutR = new Filter(sampleRate);

		decayTime = 0.5f;
		preDelayTime = 0.0f;
		modulationIntensity = 0.12f;
		stereoMode = true;

        highCutL = 1.0f;
        lowCutL = 0.0f;
        highCutR = 1.0f;
        lowCutR = 0.0f;
	}

	~Reverb()
	{
		delete reflectionGains;
		delete reflectionDelays;

		delete combFiltersPreDelayL;
		delete combFiltersPreDelayR;

		delete combFiltersL;
		delete combFiltersR;

		delete allPassFiltersL;
		delete allPassFiltersR;

		delete preAllPassFilterL;
		delete preAllPassFilterR;

		delete postAllPassFilterL;
		delete postAllPassFilterR;
	}


	void setDecayTime(float decayTime)
	{
		float d = 0.315f + decayTime * 0.65f;
		this->decayTime = audioUtils.getLogScaledValueInverted(d);
	}

	void setPreDelay(float preDelayTime)
	{
		this->preDelayTime = audioUtils.getLogScaledValue(preDelayTime);
	}

	void setStereoMode(bool stereoMode)
	{
		this->stereoMode = stereoMode;
	}

	void setLowCut(float value)
	{
        this->lowCutL = audioUtils.getLogScaledValue(value);
        this->lowCutR = audioUtils.getLogScaledValue(value);
	}

	void setHighCut(float value)
	{
        this->highCutL = audioUtils.getLogScaledValue(value);
        this->highCutR = audioUtils.getLogScaledValue(value);
	}

	// All input values [0..1]
	inline void process(float* sampleL, float* sampleR)
	{
		float revR;
		float revL;

		revL = *sampleL * 0.23f; 
		revL = combFiltersPreDelayL->process(revL, 0.0f, 0.0f, preDelayTime);
		filterLowCutL->process(&revL, lowCutL, false);
		filterHighCutL->process(&revL, highCutL, true);
		revR = *sampleR * 0.23f; 
		revR = combFiltersPreDelayR->process(revR, 0.0f, 0.0f, preDelayTime*0.5f);
		filterLowCutR->process(&revR, lowCutR, false);
		filterHighCutR->process(&revR, highCutR, true);
		

		// ----------------- Comb Filter --------------------
		float outL = 0.0f;
		float outR = 0.0f;

		float scaledRoomSize = decayTime * 0.998f;
		float sign = 1.0f;
		for (int i = 0; i < DELAY_LINES_COMB; i++)
		{ 
			outL += sign * combFiltersL[i]->processInterpolated(revL, 0.0f, scaledRoomSize, scaledRoomSize );
			outR += sign * combFiltersR[i]->processInterpolated(revR, 0.0f, scaledRoomSize, scaledRoomSize );
			sign *= -1.0f;
		}

		// ----------------- AllPass Filter ------------------
		for (int i = 0; i < DELAY_LINES_ALLPASS; i++)
		{
			outL = allPassFiltersL[i]->process(outL);
			outR = allPassFiltersR[i]->process(outR);
		}

		// ----------------- Write to output / Stereo --------
		*sampleL = outL;
		*sampleR = outR;
	}

	void createDelaysAndCoefficients(int numlines, float delayLength)
	{
		reflectionDelays = new float[numlines];
		reflectionGains = new float[numlines];

		float volumeScale = (float)(-3.0 * delayLength / log10f(0.5f));
		for (int n = numlines - 1; n >= 0; n--)
		{
			reflectionDelays[numlines -1 - n] = delayLength / powf(2.0f, (float)n / numlines); 
			reflectionGains[numlines -1 - n] = powf(10.0f, - (3.0f * reflectionDelays[numlines -1 - n]) / volumeScale);
		}
	}
};
#endif
