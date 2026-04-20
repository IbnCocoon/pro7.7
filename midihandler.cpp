
#include <circle/logger.h>
#include "midihandler.h"
#include "lutsynth.h"

static const char FromMidiHandler[] = "MidiHandler";

#define VOL_ATTACK  1
#define VOL_DECAY	2
#define VOL_SUSTAIN 3
#define VOL_RELEASE 4
#define FIL_ATTACK  5
#define FIL_DECAY	6
#define FIL_SUSTAIN 7
#define FIL_RELEASE 8

#define LED_HI_TIME 30

CMidiHandler::CMidiHandler(CInterruptSystem *pInterrupt)
:   m_pSerialMidi(nullptr),
    m_nLEDTicks(0),
    m_pVoices(nullptr)
{
    m_pSerialMidi = new CSerialMidi(pInterrupt, this);
}

CMidiHandler::~CMidiHandler(void)
{
}



bool CMidiHandler::Initialize(unsigned nBaudRate)
{
    return m_pSerialMidi->Initialize(nBaudRate);
}

void CMidiHandler::Process(void)
{
    if (m_nLEDTicks > 0)
    {
		m_nLEDTicks--;
		if (m_nLEDTicks == 0)
            m_ActLED.Off();
    }

    if (m_pSerialMidi)
        m_pSerialMidi->Process();
}

void CMidiHandler::HandleMidiMessage(u8 *pMessage, unsigned nLength)
{
    m_ActLED.On();
    m_nLEDTicks = LED_HI_TIME;

    if (!m_pVoices)
        return;

    u8 status = pMessage[0];
    u8 type   = status >> 4;
    u8 key    = pMessage[1];
    u8 vel    = pMessage[2];

    if (type == MIDI_NOTE_ON && vel > 0)
        m_pVoices->NoteOn(key, vel);
    else if (type == MIDI_NOTE_OFF || (type == MIDI_NOTE_ON && vel == 0))
        m_pVoices->NoteOff(key);
    else if (type == MIDI_CC)
    {
		//////////////////////////
		//	Osc parameter   	//
		//////////////////////////
		if (pMessage[1] == CC_OSC_1_COARSE)
		{
			float c = (float)pMessage[2]/127.0f * 24.0f - 12.0f; // -12 ... +12
			m_pVoices->SetCoarse(0, c);
		}
		if (pMessage[1] == CC_OSC_1_FINE)
		{
			float f = (float)pMessage[2]/127.0f; // 0.0f->-100ct // 1.0f->+100ct
			m_pVoices->SetFine(0, f);
		}	
		if (pMessage[1] == CC_OSC_1_SAW)
		{
			bool saw = pMessage[2];
			m_pVoices->SetWaveformSaw(0, saw);
		}
		if (pMessage[1] == CC_OSC_1_SQUARE)
		{
			bool sq = pMessage[2];
			m_pVoices->SetWaveformSquare(0, sq);
		}
		if (pMessage[1] == CC_OSC_1_PW)
		{
			float pw = (float)pMessage[2]/127.0f; // 0.0f ... 1.0f
			m_pVoices->SetPulseWidth(0, pw);
		}	
		if (pMessage[1] == CC_OSC_1_SYNC) // 0 = Off / 1 = On
		{
			bool sync = pMessage[2];
			m_pVoices->SetOsc1Sync(sync);
		}
		if (pMessage[1] == CC_OSC_1_VOL)
		{
			float v = (float)pMessage[2]/127.0f; // 0.0f ... 1.0f
			m_pVoices->SetOscVol(0, v);
		}	
		if (pMessage[1] == CC_OSC_2_KBD) // 0 = No pitch kbd trk / 1 = On
		{
			bool kbd = pMessage[2];
			m_pVoices->SetOsc2KbdTrk(kbd);
		}
		if (pMessage[1] == CC_OSC_2_LOW) // 0 = Normal pitch / 1 = Low Freq
		{
			bool low = pMessage[2];
			m_pVoices->SetOsc2LowFreq(low);
		}
		
		if (pMessage[1] == CC_OSC_2_COARSE)
		{
			float c = (float)pMessage[2]/127.0f * 24.0f - 12.0f;
			m_pVoices->SetCoarse(1, c);
		}
		if (pMessage[1] == CC_OSC_2_FINE)
		{
			float f = (float)pMessage[2]/127.0f;
			m_pVoices->SetFine(1, f);
		}	
		if (pMessage[1] == CC_OSC_2_SAW)
		{
			bool saw = pMessage[2];
			m_pVoices->SetWaveformSaw(1, saw);
		}
		if (pMessage[1] == CC_OSC_2_SQUARE)
		{
			bool sq = pMessage[2];
			m_pVoices->SetWaveformSquare(1, sq);
		}
		if (pMessage[1] == CC_OSC_2_TRI)
		{
			bool tri = pMessage[2];
			m_pVoices->SetWaveformTri(tri);
		}
		if (pMessage[1] == CC_OSC_2_PW)
		{
			float pw = (float)pMessage[2]/127.0f;
			m_pVoices->SetPulseWidth(1, pw);
		}	
		if (pMessage[1] == CC_OSC_2_VOL)
		{
			float v = (float)pMessage[2]/127.0f;
			m_pVoices->SetOscVol(1, v);
		}	


		//////////////////////////
		//	Filter parameter	//
		//////////////////////////
		if (pMessage[1] == CC_CUTOFF) // 0.0f ... 1.0f
		{
			float freq = powf( (float)pMessage[2]/127.0f, 3); 
			freq *= 20000.0f;  
			m_pVoices->SetCutoff(freq);
		}
		if (pMessage[1] == CC_RESONANCE) // 0.0f ... 1.0f
		{
			float q = (float)pMessage[2]/127.0f;
			m_pVoices->SetResonance(q);
		}
		if (pMessage[1] == CC_FIL_ENV_AMT) // 0.0f ... 1.0f
		{
			float amt = powf( (float)pMessage[2]/127.0f, 3); 
			m_pVoices->SetEnvAmt(amt);
		}
		if (pMessage[1] == CC_FIL_KBDTRK) // 0.0f ... 1.0f
		{
			float amt = powf( (float)pMessage[2]/127.0f, 3);
			m_pVoices->SetKbdTrk(amt);
		}
		if (pMessage[1] == CC_FIL_TYPE) // 0 - 5
		{
			unsigned type = pMessage[2];
			m_pVoices->SetType(type);
		}


		//////////////////////////
		//	lfo parameter   	//
		//////////////////////////
		if (pMessage[1] == CC_LFO_FREQ)
		{
			float freqHz = powf( (float)pMessage[2]/127, 2);
			freqHz = freqHz * 19.9f + 0.1f;
			m_pVoices->SetLfoFreq(freqHz);
		}	
		if (pMessage[1] == CC_LFO_SAW)
		{
			bool saw = pMessage[2];
			m_pVoices->SetLfoWaveSaw(saw);
		}	
		if (pMessage[1] == CC_LFO_SQUARE)
		{
			bool sq = pMessage[2];
			m_pVoices->SetLfoWaveSquare(sq);
		}
		if (pMessage[1] == CC_LFO_TRI)
		{
			bool tri = pMessage[2];
			m_pVoices->SetLfoWaveTri(tri);
		}
		if (pMessage[1] == CC_LFO_FM1)
		{
			bool fm1 = pMessage[2];				// 0 ... 1
			m_pVoices->SetLfoFm(0, fm1);
		}	
		if (pMessage[1] == CC_LFO_FM2)
		{
			bool fm2 = pMessage[2];				// 0 ... 1
			m_pVoices->SetLfoFm(1, fm2);
		}	
		if (pMessage[1] == CC_LFO_PWM1)
		{
			bool pwm1 = pMessage[2];				// 0 ... 1
			m_pVoices->SetPulseWidthModulation(0, pwm1);
		}	
		if (pMessage[1] == CC_LFO_PWM2)
		{
			bool pwm2 = pMessage[2];				// 0 ... 1
			m_pVoices->SetPulseWidthModulation(1, pwm2);
		}	
		if (pMessage[1] == CC_LFO_FILTER)
		{
			bool f = pMessage[2];				// 0 ... 1
			m_pVoices->SetLfoFilter(f);
		}	
		if (pMessage[1] == CC_LFO_AMP)
		{
			bool f = pMessage[2];				// 0 ... 1
			m_pVoices->SetLfoAmp(f);
		}	
		if (pMessage[1] == CC_LFO_MIX)
		{
			float mix = (float)pMessage[2]/127.0f;
			m_pVoices->SetLfoMix(mix);
		}
		
		
				
		//////////////////
		//	POLY MOD	//
		//////////////////
		if (pMessage[1] == CC_POLYMOD_FREQ)
		{
			bool polyFreq = pMessage[2];
			m_pVoices->SetPolyModFreq(polyFreq);
		}
		if (pMessage[1] == CC_POLYMOD_PW)
		{
			bool polyPw = pMessage[2];
			m_pVoices->SetPolyModPw(polyPw);
		}
		if (pMessage[1] == CC_POLYMOD_FIL)
		{
			bool polyFil = pMessage[2];
			m_pVoices->SetPolyModFil(polyFil);
		}
		if (pMessage[1] == CC_POLYMOD_OSC2)
		{
			float polyOsc2 = (float)pMessage[2]/127.0f;
			m_pVoices->SetPolyModOsc2(polyOsc2);
		}
		if (pMessage[1] == CC_POLYMOD_FILENV)
		{
			float polyFilEnv = (float)pMessage[2]/127.0f;
			m_pVoices->SetPolyModFilEnv(polyFilEnv);
		}



		//////////////////
		//	Vol ADSR	//
		//////////////////
		if (pMessage[1] == CC_VOL_ATTACK)
		{
			float timeMs = powf( (float)pMessage[2]/127, 3);
			timeMs = timeMs * 7400.0f + 1.5f;
			m_pVoices->SetEnv(VOL_ATTACK, timeMs);
		}
		if (pMessage[1] == CC_VOL_DECAY)
		{
			float timeMs = powf( (float)pMessage[2]/127, 3);
			timeMs = timeMs * 11000.0f + 5.0f;
			m_pVoices->SetEnv(VOL_DECAY, timeMs);
		}
		if (pMessage[1] == CC_VOL_SUSTAIN)
		{
			float s = (float)pMessage[2]/127.0f;
			m_pVoices->SetEnv(VOL_SUSTAIN, s);
		}
		if (pMessage[1] == CC_VOL_RELEASE)
		{
			float timeMs = powf( (float)pMessage[2]/127, 3);
			timeMs = timeMs * 11000.0f + 5.0f;
			m_pVoices->SetEnv(VOL_RELEASE, timeMs);
		}
		
		//////////////////
		//	Fil ADSR	//
		//////////////////
		if (pMessage[1] == CC_FIL_ATTACK)
		{
			float timeMs = powf( (float)pMessage[2]/127, 3);
			timeMs = timeMs * 7400.0f + 1.5f;
			m_pVoices->SetEnv(FIL_ATTACK, timeMs);
		}
		if (pMessage[1] == CC_FIL_DECAY)
		{
			float timeMs = powf( (float)pMessage[2]/127, 3);
			timeMs = timeMs * 11000.0f + 5.0f;
			m_pVoices->SetEnv(FIL_DECAY, timeMs);
		}
		if (pMessage[1] == CC_FIL_SUSTAIN)
		{
			float s = (float)pMessage[2]/127.0f;
			m_pVoices->SetEnv(FIL_SUSTAIN, s);
		}
		if (pMessage[1] == CC_FIL_RELEASE)
		{
			float timeMs = powf( (float)pMessage[2]/127, 3);
			timeMs = timeMs * 11000.0f + 5.0f;
			m_pVoices->SetEnv(FIL_RELEASE, timeMs);
		}
		
		
		// Noise Parameters //
		if (pMessage[1] == CC_NOISE_VOL)
		{
			float n = (float)pMessage[2]/127.0f;
			m_pVoices->SetNoiseVol(n);
		}
		
		//////////////////////////
		//	General Parameters	//
		//////////////////////////
		if (pMessage[1] == CC_GENERAL_MODWHEEL)
		{
			float mod = (float)pMessage[2]/127.0f;
			m_pVoices->SetModWheel(mod);
		}
		if (pMessage[1] == CC_GENERAL_UNISON)
		{
			bool u = pMessage[2];
			m_pVoices->SetUnison(u);
		}
		if (pMessage[1] == CC_GENERAL_SPREAD)
		{
			float spread = powf( (float)pMessage[2]/127, 3); 
			m_pVoices->SetUnisonSpread(spread);
		}
		if (pMessage[1] == CC_GENERAL_GLIDE)
		{
			float time = powf( (float)pMessage[2]/127, 3); // 0.0f ... 1.0f
			m_pVoices->SetGlideTime(time);
		}
		if (pMessage[1] == CC_GENERAL_UNISON_VOICES)
		{
			unsigned v = (pMessage[2]/26) + 1; // 1 ... 5 voices
			m_pVoices->SetUnisonVoices(v);
		}
		if (pMessage[1] == CC_GENERAL_GAIN) // 0.0f ... 1.0f
		{
			float gain = (float)pMessage[2]/127.0f;
			m_pVoices->SetGain(gain);
		}
		if (pMessage[1] == CC_GENERAL_VELOCITY_TO_VOLUME) // 0.0f ... 1.0f
		{
			float scale = (float)pMessage[2]/127.0f;
			m_pVoices->SetVelocityToVolume(scale);
		}
		if (pMessage[1] == CC_GENERAL_VELOCITY_TO_FILTER) // -0.5f ... 0.5f
		{
			float scale = (float)pMessage[2]/127.0f - 0.5f;
			m_pVoices->SetVelocityToFilter(scale);
		}
		if (pMessage[1] == CC_GENERAL_SUSTAIN) // 0 - 1
		{
			bool s = pMessage[2];
			m_pVoices->SetSustainPedal(s);
		}
		if (pMessage[1] == CC_GENERAL_LEGATO) // 0 - 1
		{
			bool leg = pMessage[2];
			m_pVoices->SetLegato(leg);
		}

		//////////////////////
		// fx parameters  	//
		//////////////////////
		if (pMessage[1] == CC_FX_CHORUS_I)
		{
			bool ch = pMessage[2];
			m_pVoices->SetChorusI(ch);
		}
		if (pMessage[1] == CC_FX_CHORUS_II)
		{
			bool ch = pMessage[2];
			m_pVoices->SetChorusII(ch);
		}
		if (pMessage[1] == CC_FX_DELAY_TIME_L)
		{
			float time = powf( (float)pMessage[2]/127, 1.5f); // 0.0f ... 1.0f
			m_pVoices->SetDelayTimeL(time*995.0f + 5.0f);
		}
		if (pMessage[1] == CC_FX_DELAY_TIME_R)
		{
			float time = powf( (float)pMessage[2]/127, 1.5f); // 0.0f ... 1.0f
			m_pVoices->SetDelayTimeR(time*995.0f + 5.0f);
		}
		if (pMessage[1] == CC_FX_DELAY_FB_L)
		{
			float feed = (float)pMessage[2]/127.0f;
			m_pVoices->SetDelayFeedbackL(feed);
		}
		if (pMessage[1] == CC_FX_DELAY_FB_R)
		{
			float feed = (float)pMessage[2]/127.0f;
			m_pVoices->SetDelayFeedbackR(feed);
		}
		if (pMessage[1] == CC_FX_DELAY_MIX_L)
		{
			float mix = (float)pMessage[2]/127.0f;
			m_pVoices->SetDelayMixL(mix);
		}
		if (pMessage[1] == CC_FX_DELAY_MIX_R)
		{
			float mix = (float)pMessage[2]/127.0f;
			m_pVoices->SetDelayMixR(mix);
		}
		if (pMessage[1] == CC_FX_REVERB_DECAY)
		{
			float decay = (float)pMessage[2]/127.0f;
			m_pVoices->SetReverbDecay(decay);
		}
		if (pMessage[1] == CC_FX_REVERB_LOWCUT)
		{
			float freq = (float)pMessage[2]/127.0f;
			m_pVoices->SetReverbLowCut(freq);
		}
		if (pMessage[1] == CC_FX_REVERB_HIGHCUT)
		{
			float freq = (float)pMessage[2]/127.0f;
			m_pVoices->SetReverbHighCut(freq);
		}
		if (pMessage[1] == CC_FX_REVERB_PREDELAY)
		{
			float delay = (float)pMessage[2]/127.0f;
			m_pVoices->SetReverbPreDelay(delay);
		}
		if (pMessage[1] == CC_FX_REVERB_STWIDTH)
		{
			float width = (float)pMessage[2]/127.0f;
			m_pVoices->SetReverbStereoWidth(width);
		}
		if (pMessage[1] == CC_FX_REVERB_MIX)
		{
			float mix = (float)pMessage[2]/127.0f;
			m_pVoices->SetReverbMix(mix);
		}
		// SAVE PATCH
		if (pMessage[1] == 125)
		{
			if(pMessage[2] > 64)
				m_pVoices->GetPatch();
		}
	}
	else if (type == MIDI_PROG_CHANGE)
	{
		unsigned p = pMessage[1];
		m_pVoices->SetPatch(p);
	}
	else if (type == MIDI_PITCH_BEND)
	{
		unsigned lsb = pMessage[1];    
		unsigned msb = pMessage[2];   

		// 14-bit pitch bend value (0–16383)
		unsigned bend = (msb << 7) | lsb;
		// Normalize to 0.0–1.0
		float f = bend / 16383.0f;
		
		m_pVoices->SetFine(0, f);
		m_pVoices->SetFine(1, f);
	}
}
