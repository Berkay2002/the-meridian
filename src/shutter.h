#pragma once
#include "shared.h"

FN float surveyRamp(float seconds){
   return ease(17,21,seconds)*ease(32,26,seconds);
}
FN float exposureTime(float seconds,float shutter){
   float dive=surveyRamp(seconds);
   float drop=ease(76.5f,79.7f,seconds)*ease(85.1f,81.97f,seconds);
   float lift=ease(97.23f,99.08f,seconds)*ease(104.7f,102.4f,seconds);
   float passing=ease(34.5f,37.f,seconds)*(1-ease(38.9f,41.5f,seconds));
   float canyon=ease(38.9f,41.5f,seconds)*ease(46.13f,44.78f,seconds)
               +ease(47.41f,48.94f,seconds)*ease(55.38f,53.75f,seconds);
   float ramp=.334f*(drop+lift)+.285f*passing+.46f*canyon;
   float u=fminf(shutter,1-shutter),area=1-ramp;
   float x=(u*area<.5f*ramp)?sqrtf(2*ramp*area*u):u*area+.5f*ramp;
   shutter=.5f+copysignf((.5f-x)*(1-.18f*drop),shutter-.5f);
   float liner=mix(.56f,.439f,ease(1.64f,4.7f,seconds));
   shutter=.5f+(shutter-.5f)*mix(liner,1.f,ease(9.0f,11.31f,seconds));
   float reveal=ease(18,22,seconds)*(1-ease(39,44,seconds));
   shutter=.5f+(shutter-.5f)*(1-.52f*reveal-.17f*dive);
   shutter=.5f+(shutter-.5f)*(1-.486f*passing-.37f*canyon);
   float keel=ease(59.3f,62.2f,seconds)*ease(69.95f,67.24f,seconds);
   float gallery=ease(44.78f,46.13f,seconds)*ease(48.94f,47.41f,seconds);
   float patrol=ease(84.94f,86.18f,seconds)*ease(88.89f,87.48f,seconds);
   shutter=.5f+(shutter-.5f)*(1-.545f*gallery-.435f*patrol);
   float lanterns=ease(83.5f,84.82f,seconds)*ease(86.56f,85.24f,seconds);
   shutter=.5f+(shutter-.5f)*(1-.56f*lanterns);
   float convoy=ease(53.75f,55.38f,seconds)*ease(59.61f,58.31f,seconds);
   float yard=ease(70.8f,72.32f,seconds)*ease(74.85f,73.43f,seconds);
   shutter=.5f+(shutter-.5f)*(1-.574f*convoy-.52f*yard);
   shutter=.5f+(shutter-.5f)*(1-.54f*keel);
   float climb=ease(98.13f,99.9f,seconds)*ease(104.61f,102.94f,seconds);
   shutter=.5f+(shutter-.5f)*(1-.56f*climb);
   float terminal=ease(106,110,seconds)*ease(121,117,seconds);
   shutter=.5f+(shutter-.5f)*(1-.514f*terminal);
   float out=ease(122.4f,127.6f,seconds)*ease(138.9f,135.2f,seconds);
   shutter=.5f+(shutter-.5f)*(1-.66f*out);
   float avenue=ease(39.2f,40.3f,seconds)*ease(46.f,44.7f,seconds);
   return .5f+(shutter-.5f)*mix(1.f,mix(1.7f,1.58f,ease(41.7f,43.3f,seconds)),avenue);
}
