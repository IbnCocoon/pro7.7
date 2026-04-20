//
// voicehandler.h
//
#ifndef _VOICEHANDLER_H_
#define _VOICEHANDLER_H_

#include <circle/types.h>
#include <circle/string.h>
#include <circle/multicore.h>
#include <circle/memory.h>
#include <Properties/propertiesfatfsfile.h>

#include "voice.h"
#include "patch.h"
#include "sdload.h"
#include "chorus.h"
#include "delay.h"
#include "Reverb/ReverbEngine.h"

//#define VH_MAX_VOICES	16
#define VH_MAX_VOICES	15
//#define VH_MAX_VOICES	12

enum TCoreStatus
{
	CoreStatusInit,
	CoreStatusIdle,
	CoreStatusBusy,
	CoreStatusExit,
	CoreStatusUnknown
};

class CVoiceHandler : public CMultiCoreSupport
{
public:
	// sampleRate needed for voices when NoteOn occurs
	CVoiceHandler(CMemorySystem *pMemorySystem, unsigned sampleRate);
	~CVoiceHandler();

	// MIDI events: these are the public API your existing MidiHandler/SerialMIDI can call
	void NoteOn(unsigned note, unsigned velocity);
	void NoteOff(unsigned note);
	
	/////////////////////////////
	// Setter Methods
	/////////////////////////////
	
	// Oscillator parameters
	void SetCoarse(unsigned osc, float coarse);
	void SetFine(unsigned osc, float fine);
	void SetWaveformSaw(unsigned osc, bool wave);
	void SetWaveformSquare(unsigned osc, bool wave);
	void SetWaveformTri(bool wave);
	void SetPulseWidth(unsigned osc, float pw);
	void SetOscVol(unsigned osc, float fine);
	void SetOsc2KbdTrk(bool kbd);
	void SetOsc2LowFreq(bool low);
	void SetOsc1Sync(bool sync);

	// Filter Parameters
	void SetCutoff(float freq);
	void SetResonance(float res);
	void SetEnvAmt(float amt);
	void SetKbdTrk(float amt);
	void SetType(unsigned type);
	
	// Lfo Parameters
	void SetLfoFreq(float freq);
	void SetLfoWaveSaw(bool wave);
	void SetLfoWaveSquare(bool wave);
	void SetLfoWaveTri(bool wave);
	void SetLfoFm(unsigned osc, bool fm);
	void SetPulseWidthModulation(unsigned osc, bool pwm);
	void SetLfoFilter(bool fil);
	void SetLfoAmp(bool amp);
	void SetLfoMix(float mix);
	
	// PolyMod Parameters
	void SetPolyModFreq(bool polyFreq);
	void SetPolyModPw(bool polyPw);
	void SetPolyModFil(bool polyFil);
	void SetPolyModOsc2(float polyOsc2);
	void SetPolyModFilEnv(float polyFilEnv);
	
	// Envelope Parameters
	void SetEnv(unsigned param, float value);
	
	// Noise Parameters
	void SetNoiseVol(float n);
	
	// General Parameters
	void SetModWheel(float mod);
	void SetUnisonVoices(unsigned v);
	void SetUnison(bool u);
	void SetUnisonSpread(float spread);
	void SetGlideTime(float time);
	void SetLegato(bool leg);
	void SetGain(float gain);
	void SetVelocityToVolume(float scale);
	void SetVelocityToFilter(float scale);
	void SetSustainPedal(bool s);
	
	// Fx Parameters
	void SetChorusI(bool chI);
	void SetChorusII(bool chII);
    void SetDelayTimeL(float time);
    void SetDelayTimeR(float time);
    void SetDelayFeedbackL(float feed);
    void SetDelayFeedbackR(float feed);
    void SetDelayMixL(float mix);
    void SetDelayMixR(float mix);
    void SetReverbDecay(float decay);
    void SetReverbLowCut(float freq);
    void SetReverbHighCut(float freq);
    void SetReverbPreDelay(float delay);
    void SetReverbStereoWidth(float width);
    void SetReverbMix(float mix);
    
	/////////////////////////////
	// Getter Methods
	/////////////////////////////
    
	float GetCoarse(unsigned osc) const { return m_voices[0].GetCoarse(osc); }
	float GetFine(unsigned osc) const { return m_fine[osc]; }
	float GetPulseWidth(unsigned osc) const { return m_voices[0].GetPulseWidth(osc); }
	float GetOscVol(unsigned osc) const { return m_voices[0].GetOscVol(osc); }
	bool GetWaveformSaw(unsigned osc) const { return m_voices[0].GetWaveformSaw(osc); }
	bool GetWaveformSquare(unsigned osc) const { return m_voices[0].GetWaveformSquare(osc); }
	bool GetWaveformTri() const { return m_voices[0].GetWaveformTri(); }
	bool GetOsc2KbdTrk() const { return m_voices[0].GetOsc2KbdTrk(); }
	bool GetOsc2LowFreq() const { return m_voices[0].GetOsc2LowFreq(); }
	bool GetOsc1Sync() const { return m_voices[0].GetOsc1Sync(); }
	
	float GetCutoff() const { return m_voices[0].GetCutoff(); }
	float GetResonance() const { return m_voices[0].GetResonance(); }
	float GetEnvAmt() const { return m_voices[0].GetFilterEnvAmt(); }
	float GetKbdTrk() const { return m_voices[0].GetFilterKbdTrk(); }
	float GetType() const { return m_voices[0].GetFilterType(); }

    float GetLfoFreq() const { return m_voices[0].GetLfoFreq(); }
    bool GetLfoWaveSaw() const { return m_voices[0].GetLfoWaveSaw(); }
    bool GetLfoWaveSquare() const { return m_voices[0].GetLfoWaveSquare(); }
    bool GetLfoWaveTri() const { return m_voices[0].GetLfoWaveTri(); }
    bool GetLfoFm(unsigned osc) const { return m_voices[0].GetLfoFm(osc); }
    bool GetPulseWidthModulation(unsigned osc) const { return m_voices[0].GetPulseWidthModulation(osc); }
    bool GetLfoFilter() const { return m_voices[0].GetLfoFilter(); }
    bool GetLfoAmp() const { return m_voices[0].GetLfoAmp(); }
    float GetLfoMix() const { return m_voices[0].GetLfoMix(); }
    
    bool GetPolyModFreq() const { return m_voices[0].GetPolyModFreq(); }
    bool GetPolyModPw() const { return m_voices[0].GetPolyModPw(); }
    bool GetPolyModFil() const { return m_voices[0].GetPolyModFil(); }
    float GetPolyModOsc2() const { return m_voices[0].GetPolyModOsc2(); }
    float GetPolyModFilEnv() const { return m_voices[0].GetPolyModFilEnv(); }
    
    float GetEnvelope(unsigned param) { return m_voices[0].GetEnvelope(param); }
    float GetNoiseVol() const { return m_voices[0].GetNoiseVol(); }
    unsigned GetUnisonVoices() const { return m_unisonVoices; }
    bool GetUnison() const { return m_unison; }
    float GetUnisonSpread() const { return m_spread; }
    float GetGlideTime() { return m_glideTime; }
    bool GetLegato() const { return m_legato; }
    float GetGain() { return m_voices[0].GetGain(); }
    float GetVelocityToVolume() const { return m_voices[0].GetVelocityToVolume(); }
    float GetVelocityToFilter() const { return m_voices[0].GetVelocityToFilter(); }
    
    bool GetChorusI() const { return m_chorusI; }
    bool GetChorusII() const { return m_chorusII; }
    float GetDelayTimeL() const { return m_pDelay->GetDelayTimeL(); }
    float GetDelayTimeR() const { return m_pDelay->GetDelayTimeR(); }
    float GetDelayFeedbackL() const { return m_pDelay->GetFeedbackL(); }
    float GetDelayFeedbackR() const { return m_pDelay->GetFeedbackR(); }
    float GetDelayMixL() const { return m_pDelay->GetMixL(); }
    float GetDelayMixR() const { return m_pDelay->GetMixR(); }
	float GetReverbMix(void) { return m_pReverb->getMix(); }
	float GetReverbDecayTime(void) { return m_pReverb->getDecayTime(); }
	float GetReverbPreDelay(void) { return m_pReverb->getPreDelay(); }
	float GetReverbLowCut(void) { return m_pReverb->getLowCut(); }
	float GetReverbHighCut(void) { return m_pReverb->getHighCut(); }
	float GetReverbStereoWidth(void) { return m_pReverb->getStereoWidth(); }
    
	// Voice access for Synth:
	// RenderVoice writes the specified voice's mono samples into pBuffer
	float RenderVoice(unsigned index);
	void RenderMixedVoices(float* outL, float* outR);
	void GetMixedVoices(float *pOutBuffer, unsigned nFrames, unsigned nChannels);
	
	// Return number of voices
	unsigned GetVoiceCount() const { return VH_MAX_VOICES; }

	// Return number of active voices (helper)
	unsigned GetActiveVoiceCount() const;
	
	bool IsVoiceActive(unsigned index) const { return m_voices[index].IsActive(); }

	boolean Initialize (void);
	void Run (unsigned nCore);			// secondary core entry
	
	void ResetVoiceHandler(void);
	void InitPatches(CSDLoad* pSD);
	void SetPatch(unsigned patch);
	void GetPatch(void);
	
private:
	CVoice 			 m_voices[VH_MAX_VOICES];
	unsigned 		 m_sampleRate;
	CPatch			 m_patch;
	CSDLoad*		 m_pSD;
	Chorus*			 m_pChorus[4];
	StereoDelay*	 m_pDelay;
	ReverbEngine*	 m_pReverb;
	
	unsigned		m_nFrames;
	
	unsigned		m_activeCount;
	bool			m_unison;
	unsigned		m_unisonVoices;
	float			m_spread;
	float			m_fine[2];
	bool			m_sustain;
	signed			m_sustainNotes[VH_MAX_VOICES];
	bool			m_legato;
	float			m_glideTime;
	
	bool			m_chorusI;
	bool			m_chorusII;
	
	bool			m_split;
	unsigned		m_splitNote;
	bool			m_layer;
	unsigned		m_layerCount;
	
	unsigned		m_currentPatch;
	
	volatile TCoreStatus m_CoreStatus[CORES];
	volatile float m_voicesBuffer[CORES];
};

#endif
