#pragma once

#include <limits>
#include <type_traits> 

#include "AE_EffectCB.h"
#include "AE_Effect.h"   
#include "AE_EffectSuites.h"
#include "AEFX_SuiteHelper.h"
#include "AE_Macros.h"

#include "stringutil.h"
#include "Logger.h"

#include "TTAEPluginFunctions.h"
#include "TTAEPluginProcessor.h"
#include "ChromeErazorParams.h"
#include "ChromeErazorPreRenderData.h"

namespace chrome {

class ChromeErazorProcessor;

//*****************************************************************************
// KeyIterationContext
//
// helpStruct
//*****************************************************************************
struct KeyIterationContext {
  const ChromeErazorProcessor * Processor = nullptr;
  const ChromeErazorParams * Params = nullptr;
  const KeySelectParam * KeySelector = nullptr;
  KeyMode Mode = KeyMode::KEY_ONLY;
  float Desaturation = 0.0f;
  float Luminance = 0.0f;
  float DesatAntiOvercomp = 0.0f;
  float KeyTweakBackground = 0.0f;
  float KeyTweakForeground = 0.0f;
  PF_PixelFloat KeyColor;
  float ColorReconstruction = 0.0f;
  float RemoveToColor = 0.0f;
  PF_PixelFloat RemoveColor;
  float BlendToColor = 0.0f;
  PF_PixelFloat BlendColor;

  PF_PixelFloat ColorKeyHair;
  float ColorKeyHairTolerance = 0.0f;
  float ColorKeyHairRamp = 0.0f;
  float KeyHairGain = 0.0f;
  float KeyHairGainCeiling = 0.0f;
  float KeyHairTransparencyLow = 0.0f;
  float KeyHairTransparencyHigh = 0.0f;
  float KeyHairColorize = 0.0f;
  PF_PixelFloat HairColor;

  // precomputed hair reference color in YUV — constant per frame
  float YHairBack = 0.0f;
  float UHairBack = 0.0f;
  float VHairBack = 0.0f;




};

//*****************************************************************************
//*                           ChromeErazorProcessor                           *
//*                                                                           *
//*              main working class for three sixty plugin                    *
//*                                                                           *
//*****************************************************************************
class ChromeErazorProcessor : public TTAEPluginProcessor {

  public:

    //constructor 
    ChromeErazorProcessor();

    //gets the buffer size we need
    virtual unsigned int GetProcessBufferSize(const unsigned int width, const unsigned int height) const;
    virtual unsigned int GetInitialSequenceDataSize(const unsigned int width, const unsigned int height) const;

    //called in smart pre render
    virtual PF_Err GetRenderDimensions(PF_InData	* const in_data, PF_OutData * const out_data, A_long& renderWidth, A_long& renderHeight) const;

    //fill during pre render this data will be returned in render
    virtual TTAEPreRenderData* CreateRenderPreRenderData();

    //do all calculations you can do before rendering here
    virtual PF_Err PreRenderCalculations(TTAEPreRenderData* const renderData);

    //main render method
    //overriden from TTAEPluginProcessor
    virtual std::unique_ptr<TTAEProcessDataToStore> RenderImage(const TTAEImageInfos& imgInfos,
                                                                const TTAEPluginParamStruct& parameters,
                                                                PF_LayerDef * const inputLayer,
                                                                PF_LayerDef * const outputLayer,
                                                                PF_InData	* const in_data,
                                                                PF_OutData * const out_data,
                                                                TTAEPluginSequenceData& sequenceData,
                                                                TTAEPreRenderData* const renderData,
                                                                void * const processBuffer);
  private:

    //iteration methods pixel by pixel
    static PF_Err KeyPixel8(void* iterationValues, A_long x, A_long y, PF_Pixel* in, PF_Pixel* out);
    static PF_Err KeyPixel16(void* iterationValues, A_long x, A_long y, PF_Pixel16* in, PF_Pixel16* out);
    static PF_Err KeyPixel32(void* iterationValues, A_long x, A_long y, PF_PixelFloat* in, PF_PixelFloat* out);

    //keying pixel by pixel
    PF_Err KeySimplePixel(const KeySelectParam * const keyselector, 
                          const KeyIterationContext * const values,
                          const PF_PixelFloat* const in, 
                          PF_PixelFloat* const out) const;


    //help and conversion
    void RGBFromYUV(const PF_FpShort Y, const PF_FpShort U, const PF_FpShort V, PF_FpShort& R, PF_FpShort& G, PF_FpShort& B) const;
    PF_FpShort YFromRGB(const PF_FpShort R, const PF_FpShort G, const PF_FpShort B) const;
    PF_FpShort UFromRGB(const PF_FpShort R, const PF_FpShort G, const PF_FpShort B) const;
    PF_FpShort VFromRGB(const PF_FpShort R, const PF_FpShort G, const PF_FpShort B) const;

    float SelectSlope(const float width, const float tolerance, const float sample) const;
};


}