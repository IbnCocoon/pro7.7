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

#if !defined(__ReverbEngine_h)
#define __ReverbEngine_h

#include "Reverb.h"

class ReverbEngine 
{
public:
	Reverb* reverb;

	float m_dry;
	float m_wet;
	float m_stereoWidth;
	float m_lowCut;
	float m_highCut;
	float m_decayTime;
	float m_preDelay;
	
	ReverbEngine(float sampleRate) 
	{
		initialize(sampleRate);
	}

	~ReverbEngine()
	{
		delete reverb;
	}

	void setMix(float m)
	{
		m_dry = 1.0f - m;
		m_wet = m;
	}
	
	void setDecayTime(float decayTime)
	{
		m_decayTime = decayTime;
		reverb->setDecayTime(decayTime);
	}

	void setPreDelay(float preDelay)
	{
		m_preDelay = preDelay;
		reverb->setPreDelay(preDelay);
	}

	void setLowCut(float value)
	{
		m_lowCut = value;
		reverb->setLowCut(value);
	}

	void setHighCut(float value)
	{
		m_highCut = value;
		reverb->setHighCut(value);
	}

	void setStereoWidth(float stereoWidth)
	{
		m_stereoWidth = stereoWidth;
	}

	void initialize(float sampleRate)
	{
		reverb = new Reverb((int)sampleRate);

		m_dry = 1.0f;
		m_wet = 0.0f;
		m_stereoWidth = 1.0f;
	}

	float getMix(void) { return m_wet; }
	float getDecayTime(void) { return m_decayTime; }
	float getPreDelay(void) { return m_preDelay; }
	float getLowCut(void) { return m_lowCut; }
	float getHighCut(void) { return m_highCut; }
	float getStereoWidth(void) { return m_stereoWidth; }

	void process(float *sampleL, float *sampleR) 
	{
	    float drysampleL = *sampleL;
	    float drysampleR = *sampleR;

	    reverb->process(sampleL, sampleR);

	    // Process Stereo
	    float wet1 = m_wet * (m_stereoWidth * 0.5f + 0.5f);
	    float wet2 = m_wet * ((1.0f - m_stereoWidth) * 0.5f);
	    float resultL = *sampleL * wet1 + *sampleR * wet2 + drysampleL * m_dry;
	    float resultR = *sampleR * wet1 + *sampleL * wet2 + drysampleR * m_dry;
	    
	    *sampleL = resultL;
	    *sampleR = resultR;
	}
};
#endif

