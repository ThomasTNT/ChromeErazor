#include "ChromeErazorProcessor.h"

//*****************************************************************************
//*                           ChromeErazorProcessor                             *
//*                                                                           *
//*              main working class for chrome erazor plugin                 *
//*                                                                           *
//*****************************************************************************


//************
// constructor 
//************
chrome::ChromeErazorProcessor::ChromeErazorProcessor() {
  Logger::getInstance().println("ChromeErazorProcessor::ChromeErazorProcessor");
}

//*****************************
// GetProcessBufferSize
//
// gets the buffer size we need
//*****************************
unsigned int chrome::ChromeErazorProcessor::GetProcessBufferSize(const unsigned int width, const unsigned int height) const {
  Logger::getInstance().println("ChromeErazorProcessor::GetProcessBufferSize width: ");
  return 0;
}

//******************************************************
//GetInitialSequenceDataSize
//
// estimates the inital size we allocate in the sequence
//******************************************************
unsigned int chrome::ChromeErazorProcessor::GetInitialSequenceDataSize(const unsigned int width, const unsigned int height) const {
  Logger::getInstance().println("ChromeErazorProcessor::GetInitialSequenceDataSize width: ");
  return 0;
}


//***************************
// GetRenderDimensions
//
// called in smart pre render
//***************************
PF_Err chrome::ChromeErazorProcessor::GetRenderDimensions(PF_InData	* const in_data, PF_OutData * const out_data, A_long& renderWidth, A_long& renderHeight) const {
  return GetCompostionSize(in_data, out_data, renderWidth, renderHeight);
}

//************************************************************
// CreateRenderPreRenderData
//
// fill during pre render this data will be returned in render
//************************************************************
TTAEPreRenderData* chrome::ChromeErazorProcessor::CreateRenderPreRenderData() {
  return new ChromeErazorPreRenderData;
}

//************************************************************
// PreRenderCalculations
//
// do all calculations you can do before rendering here
//************************************************************
PF_Err chrome::ChromeErazorProcessor::PreRenderCalculations(TTAEPreRenderData* const renderData) {
  PF_Err err = PF_Err_NONE;

  ChromeErazorPreRenderData * const renderDataChromeErazor = dynamic_cast<ChromeErazorPreRenderData*>(renderData);



  return err;
}



//***********************************
// RenderImage
//
// main render method
// overriden from TTAEPluginProcessor
//***********************************
std::unique_ptr<TTAEProcessDataToStore> chrome::ChromeErazorProcessor::RenderImage(const TTAEImageInfos& imgInfos,
                                                                                   const TTAEPluginParamStruct& parameters,
                                                                                   PF_LayerDef * const inputLayer,
                                                                                   PF_LayerDef * const outputLayer,
                                                                                   PF_InData	* const in_data,
                                                                                   PF_OutData * const out_data,
                                                                                   TTAEPluginSequenceData& sequenceData,
                                                                                   TTAEPreRenderData* const renderData,
                                                                                   void * const processBuffer)
{
  Logger::getInstance().println("chrome::ChromeErazorProcessor::RenderImage");

  PF_Err err = PF_Err_NONE;
 
  const ChromeErazorParams& params = dynamic_cast<const ChromeErazorParams&>(parameters);
  KeyIterationContext iterationValues;
  iterationValues.Processor = this;
  iterationValues.Params = &params;
  iterationValues.KeySelector = params.GetKeySelect();
  iterationValues.Mode = params.GetKeyMode();
  iterationValues.Desaturation = params.GetDesaturation();
  iterationValues.Luminance = params.GetLuminance();
  iterationValues.DesatAntiOvercomp = params.GetDesatAntiOvercomp();
  iterationValues.KeyTweakBackground = params.GetKeyTweakBackground();
  iterationValues.KeyTweakForeground = params.GetKeyTweakForeground();
  const PF_Pixel keycolor = params.GetKeyColor();
  iterationValues.KeyColor = { static_cast<PF_FpShort>(keycolor.alpha) / static_cast<PF_FpShort>(PF_MAX_CHAN8),
                               static_cast<PF_FpShort>(keycolor.red) / static_cast<PF_FpShort>(PF_MAX_CHAN8),
                               static_cast<PF_FpShort>(keycolor.green) / static_cast<PF_FpShort>(PF_MAX_CHAN8),
                               static_cast<PF_FpShort>(keycolor.blue) / static_cast<PF_FpShort>(PF_MAX_CHAN8)};
  iterationValues.ColorReconstruction = params.GetColorReconstruction();
  iterationValues.RemoveToColor = params.GetRemoveToColor();
  const PF_Pixel removecolor = params.GetRemoveColor();
  iterationValues.RemoveColor = { static_cast<PF_FpShort>(removecolor.alpha) / static_cast<PF_FpShort>(PF_MAX_CHAN8),
                                  static_cast<PF_FpShort>(removecolor.red) / static_cast<PF_FpShort>(PF_MAX_CHAN8),
                                  static_cast<PF_FpShort>(removecolor.green) / static_cast<PF_FpShort>(PF_MAX_CHAN8),
                                  static_cast<PF_FpShort>(removecolor.blue) / static_cast<PF_FpShort>(PF_MAX_CHAN8)};
  iterationValues.BlendToColor = params.GetBlendToColor();
  const PF_Pixel blendcolor = params.GetBlendColor();
  iterationValues.BlendColor = { static_cast<PF_FpShort>(blendcolor.alpha) / static_cast<PF_FpShort>(PF_MAX_CHAN8),
                                 static_cast<PF_FpShort>(blendcolor.red) / static_cast<PF_FpShort>(PF_MAX_CHAN8),
                                 static_cast<PF_FpShort>(blendcolor.green) / static_cast<PF_FpShort>(PF_MAX_CHAN8),
                                 static_cast<PF_FpShort>(blendcolor.blue) / static_cast<PF_FpShort>(PF_MAX_CHAN8)};


  const PF_Pixel colorKeyHair = params.GetColorKeyHair();
  iterationValues.ColorKeyHair = { static_cast<PF_FpShort>(colorKeyHair.alpha) / static_cast<PF_FpShort>(PF_MAX_CHAN8),
                                   static_cast<PF_FpShort>(colorKeyHair.red) / static_cast<PF_FpShort>(PF_MAX_CHAN8),
                                   static_cast<PF_FpShort>(colorKeyHair.green) / static_cast<PF_FpShort>(PF_MAX_CHAN8),
                                   static_cast<PF_FpShort>(colorKeyHair.blue) / static_cast<PF_FpShort>(PF_MAX_CHAN8) };
  iterationValues.ColorKeyHairTolerance = params.GetColorKeyHairTolerance();
  iterationValues.ColorKeyHairRamp = params.GetColorKeyHairRamp();
  iterationValues.KeyHairGain = params.GetKeyHairGain();
  iterationValues.KeyHairGainCeiling = params.GetKeyHairGainCeiling();
  iterationValues.KeyHairTransparencyLow = params.GetKeyHairTransparencyLow();
  iterationValues.KeyHairTransparencyHigh = params.GetKeyHairTransparencyHigh();
  iterationValues.KeyHairColorize = params.GetKeyHairColorize();
  const PF_Pixel hairColor = params.GetKeyHairColor();
  iterationValues.HairColor = { static_cast<PF_FpShort>(hairColor.alpha) / static_cast<PF_FpShort>(PF_MAX_CHAN8),
                                   static_cast<PF_FpShort>(hairColor.red) / static_cast<PF_FpShort>(PF_MAX_CHAN8),
                                   static_cast<PF_FpShort>(hairColor.green) / static_cast<PF_FpShort>(PF_MAX_CHAN8),
                                   static_cast<PF_FpShort>(hairColor.blue) / static_cast<PF_FpShort>(PF_MAX_CHAN8) };

  // precompute hair reference color in YUV once per frame
  iterationValues.YHairBack = YFromRGB(iterationValues.ColorKeyHair.red, iterationValues.ColorKeyHair.green, iterationValues.ColorKeyHair.blue);
  iterationValues.UHairBack = UFromRGB(iterationValues.ColorKeyHair.red, iterationValues.ColorKeyHair.green, iterationValues.ColorKeyHair.blue);
  iterationValues.VHairBack = VFromRGB(iterationValues.ColorKeyHair.red, iterationValues.ColorKeyHair.green, iterationValues.ColorKeyHair.blue);




  
  const PF_PixelFormat format = GetPixelFormat(in_data, out_data, inputLayer);

  switch (format) {
    //8 bit
    case (PF_PixelFormat_ARGB32): {
      AEFX_SuiteScoper<PF_Iterate8Suite2> iterateSuite(in_data, kPFIterate8Suite, kPFIterate8SuiteVersion2, out_data);
      AEFX_SuiteScoper<PF_Sampling8Suite1> samplingSuite(in_data, kPFSampling8Suite, kPFSampling8SuiteVersion1, out_data);
      iterateSuite->iterate(in_data,
                            0,
                            inputLayer->height,
                            inputLayer,
                            nullptr,
                            const_cast<void*>(static_cast<const void*>(&iterationValues)),
                            KeyPixel8,
                            outputLayer);
      break;
    }
    //16 bit
    case (PF_PixelFormat_ARGB64): {
      AEFX_SuiteScoper<PF_Iterate16Suite2> iterateSuite(in_data, kPFIterate16Suite, kPFIterate16SuiteVersion2, out_data);
      iterateSuite->iterate(in_data,
                            0,
                            inputLayer->height,
                            inputLayer,
                            nullptr,
                            const_cast<void*>(static_cast<const void*>(&iterationValues)),
                            KeyPixel16,
                            outputLayer);
      break;
    }
    //float
    case (PF_PixelFormat_ARGB128): {
      AEFX_SuiteScoper<PF_IterateFloatSuite2> iterateSuite(in_data, kPFIterateFloatSuite, kPFIterateFloatSuiteVersion2, out_data);
      AEFX_SuiteScoper<PF_SamplingFloatSuite1> samplingSuite(in_data, kPFSamplingFloatSuite, kPFSamplingFloatSuiteVersion1, out_data);
      iterateSuite->iterate(in_data,
                            0,
                            inputLayer->height,
                            inputLayer,
                            nullptr,
                            const_cast<void*>(static_cast<const void*>(&iterationValues)),
                            KeyPixel32,
                            outputLayer);
      break;
    }
    default:
      err = PF_Err_BAD_CALLBACK_PARAM;
      break;
  }

  Logger::getInstance().println("chrome::ChromeErazorProcessor end");

  return nullptr;
}

//************
// KeyPixel8 
//************
PF_Err chrome::ChromeErazorProcessor::KeyPixel8(void* iterationValues, A_long x, A_long y, PF_Pixel* in, PF_Pixel* out) {
  PF_Err err = PF_Err_NONE;

  PF_PixelFloat pixel32;
  pixel32.red = static_cast<PF_FpShort>(in->red) / static_cast<PF_FpShort>(PF_MAX_CHAN8);
  pixel32.green = static_cast<PF_FpShort>(in->green) / static_cast<PF_FpShort>(PF_MAX_CHAN8);
  pixel32.blue = static_cast<PF_FpShort>(in->blue) / static_cast<PF_FpShort>(PF_MAX_CHAN8);
  pixel32.alpha = static_cast<PF_FpShort>(in->alpha) / static_cast<PF_FpShort>(PF_MAX_CHAN8);

  PF_PixelFloat pixel32Result;
  ERR(KeyPixel32(iterationValues, x, y, &pixel32, &pixel32Result));

  if (err == PF_Err_NONE) {
    out->red = static_cast<A_u_char>(pixel32Result.red * PF_MAX_CHAN8);
    out->green = static_cast<A_u_char>(pixel32Result.green * PF_MAX_CHAN8);
    out->blue = static_cast<A_u_char>(pixel32Result.blue * PF_MAX_CHAN8);
    out->alpha = static_cast<A_u_char>(pixel32Result.alpha * PF_MAX_CHAN8);
  }

  return err;
}

//************
// KeyPixel16 
//************
PF_Err chrome::ChromeErazorProcessor::KeyPixel16(void* iterationValues, A_long x, A_long y, PF_Pixel16* in, PF_Pixel16* out) {
  PF_Err err = PF_Err_NONE;
  
  PF_PixelFloat pixel32;
  pixel32.red = static_cast<PF_FpShort>(in->red) / static_cast<PF_FpShort>(PF_MAX_CHAN16);
  pixel32.green = static_cast<PF_FpShort>(in->green) / static_cast<PF_FpShort>(PF_MAX_CHAN16);
  pixel32.blue = static_cast<PF_FpShort>(in->blue) / static_cast<PF_FpShort>(PF_MAX_CHAN16);
  pixel32.alpha = static_cast<PF_FpShort>(in->alpha) / static_cast<PF_FpShort>(PF_MAX_CHAN16);

  PF_PixelFloat pixel32Result;
  ERR(KeyPixel32(iterationValues, x, y, &pixel32, &pixel32Result));

  if (err == PF_Err_NONE) {
    out->red = static_cast<A_u_short>(pixel32Result.red * PF_MAX_CHAN16);
    out->green = static_cast<A_u_short>(pixel32Result.green * PF_MAX_CHAN16);
    out->blue = static_cast<A_u_short>(pixel32Result.blue * PF_MAX_CHAN16);
    out->alpha = static_cast<A_u_short>(pixel32Result.alpha * PF_MAX_CHAN16);
  }
  return err;
}

//************
// KeyPixel32 
//************
PF_Err chrome::ChromeErazorProcessor::KeyPixel32(void* iterationValues, A_long x, A_long y, PF_PixelFloat* in, PF_PixelFloat* out) {
  PF_Err err = PF_Err_NONE;
  const KeyIterationContext * const values = static_cast<const KeyIterationContext*>(iterationValues);
  ERR(values->Processor->KeySimplePixel(values->KeySelector, values, in, out));
  return err;
}

//************
// KeyImage 
//************
PF_Err chrome::ChromeErazorProcessor::KeySimplePixel(const KeySelectParam * const keyselector, 
                                                     const KeyIterationContext * const values,
                                                     const PF_PixelFloat* const in, 
                                                     PF_PixelFloat* const out) const 
{
  PF_Err err = PF_Err_NONE;

  PF_FpShort Rin = in->red;
  PF_FpShort Gin = in->green;
  PF_FpShort Bin = in->blue;

  const PF_FpShort Uin = UFromRGB(Rin, Gin, Bin);
  const PF_FpShort Vin = VFromRGB(Rin, Gin, Bin);

  // Clamp the U and V values to the 0.0f-1.0f range.
  const unsigned int Ug = static_cast<unsigned int>(std::min(1.0f, std::max(0.0f, Uin)) * keyselector->GetChromaRes());
  const unsigned int Vg = static_cast<unsigned int>(std::min(1.0f, std::max(0.0f, Vin)) * keyselector->GetChromaRes());
  
  PF_FpShort kKey;           //key as determinend by keying function (original key)
  PF_FpShort kProcessing;    //desaturation, color processing
  PF_FpShort kTransparency;  //transparency (alpha) usally the same as kProcessing
  PF_FpShort Ukey, Vkey;
  PF_FpShort Ykey = values->Luminance;

  //in background
  const float Ugf = static_cast<float>(Ug);
  const float Vgf = static_cast<float>(Vg);

  if (keyselector->GetBackgroundLine().Surrounded(Ugf, Vgf)) {
    kKey = 1.0f; //complety transparent (k = 1 - alpha)
    Ukey = Uin;
    Vkey = Vin;
  }
  //in foreground
  else if (keyselector->GetForegroundLine().Surrounded(Ugf, Vgf)) {
    kKey = 0.0f;
    Ukey = Uin; //doesn't matter, so we use the original value
    Vkey = Vin; //doesn't matter, so we use the original value
  }
  //there is no foreground defined -> all is foreground
  //except those points which are inside background
  else if (keyselector->GetForegroundLine().IsEmpty()) {
    kKey = 0.0f;
    Ukey = Uin; //doesn't matter, so we use the original value
    Vkey = Vin; //doesn't matter, so we use the original value
  }
  //if there is no backgroundground defined -> all is background
  //except those point which are inside foreground
  else if (keyselector->GetBackgroundLine().IsEmpty()) {
    kKey = 1.0f;
    Ukey = Uin;
    Vkey = Vin;
  }
  //calculate k and key color when point is in between
  else {
    float df = keyselector->GetForegroundLine().DistanceFromLine(Ugf, Vgf);
    if (df < 0) df = 0.0f;
    float db = keyselector->GetBackgroundLine().DistanceFromLine(Ugf, Vgf);
    if (db < 0) db = 0.0f;
    const float dSum = df + db;
    kKey = (dSum > 0.0f) ? static_cast<PF_FpShort>(df / dSum) : 0.0f;
    float ukeyd, vkeyd;
    keyselector->GetBackgroundLine().GetNearestPointOnLine(Ugf, Vgf, ukeyd, vkeyd);
    Ukey = static_cast<PF_FpShort>(ukeyd) / keyselector->GetChromaRes();
    Vkey = static_cast<PF_FpShort>(vkeyd) / keyselector->GetChromaRes();
  }

  //set keys in the beginning
  kProcessing = kKey;
  kTransparency = kKey;

  PF_FpShort Rkey, Gkey, Bkey;
  RGBFromYUV(Ykey, Ukey, Vkey, Rkey, Gkey, Bkey);
  Rkey = std::min(1.0f, std::max(0.0f, Rkey));
  Gkey = std::min(1.0f, std::max(0.0f, Gkey));
  Bkey = std::min(1.0f, std::max(0.0f, Bkey));

  //tweak key value
  if (values->KeyTweakBackground > 0.0f || values->KeyTweakForeground > 0.0f) {
    const float kb = values->KeyTweakBackground;
    const float kf = values->KeyTweakForeground;

    const float r = 1.0f - 0.5f * std::min(1.0f, 2.0f * kb);
    const float l = 0.5f * std::min(1.0f, 2.0f * kf);

    if (l >= r) {
      kTransparency = (kTransparency >= r) ? 1.0f : 0.0f;
    }
    else if (kTransparency <= l) {
      kTransparency = 0.0f;
    }
    else if (kTransparency >= r) {
      kTransparency = 1.0f;
    }
    else {
      kTransparency = (kTransparency - l) / (r - l);
    }

    //at the moment
    kProcessing = kTransparency;
  }

  //hair enhancement
  float hairEnhance = 0.0f;
  if (kKey > 0.0f && values->KeyHairGain > 0.0f) {

    const float YHairBack = values->YHairBack;
    const float UHairBack = values->UHairBack;
    const float VHairBack = values->VHairBack;

    const PF_FpShort dU = UHairBack - Uin;
    const PF_FpShort dV = VHairBack - Vin;
    const float dUV = std::sqrt(dU * dU + dV * dV);
    hairEnhance = SelectSlope(values->ColorKeyHairTolerance, values->ColorKeyHairRamp, dUV);
    //hairEnhance is the area if we should do hair enhancement, not the amount
    if (hairEnhance > 0.0f) {
      const float Yin = YFromRGB(in->red, in->green, in->blue);

      //apply gain to k
      float darker = YHairBack - Yin;
      if (darker < 0.0f) darker = 0.0f;

      const float GAIN_FACTOR = 50.0f; //just an arbitrary value to give a good anhancement
      float keyEnhance = values->KeyHairGain * hairEnhance * darker * GAIN_FACTOR;
      const float ceiling = values->KeyHairGainCeiling;
      if (keyEnhance > ceiling) keyEnhance = ceiling;
      if (keyEnhance > kKey) keyEnhance = kKey;

      const float kNewEnhanced = kKey - keyEnhance;
      kProcessing = kNewEnhanced;

      //correct transparency 
      const float normalizedDarkness = (YHairBack > 0.0f) ? (darker / YHairBack) : 0.0f;
      float trans = values->KeyHairTransparencyHigh * (1.0f - values->KeyHairTransparencyLow * normalizedDarkness * 5);
      trans = std::min(1.0f, std::max(0.0f, trans));
      kTransparency = kNewEnhanced + (kKey - kNewEnhanced) * trans;

      //correct color 
      //PF_FpShort Rcolored, Gcolored, Bcolored;
     
      const PF_FpShort Rpredesat = keyEnhance * Rkey * values->Desaturation;
      const PF_FpShort Gpredesat = keyEnhance * Gkey * values->Desaturation;
      const PF_FpShort Bpredesat = keyEnhance * Bkey * values->Desaturation;
      Rin = Rin - Rpredesat;
      Gin = Gin - Gpredesat;
      Bin = Bin - Bpredesat;

      const float colorFactor = keyEnhance * hairEnhance * values->KeyHairColorize;// : 0.0f; // *(1.0f - kNewEnhanced);
      const float colorFactorInvers = 1.0f - colorFactor;

      Rin = Rin * colorFactorInvers + colorFactor * values->HairColor.red;
      Gin = Gin * colorFactorInvers + colorFactor * values->HairColor.green;
      Bin = Bin * colorFactorInvers + colorFactor * values->HairColor.blue;
    }
  }

  PF_FpShort Rout, Gout, Bout, Alpha;

  //only key signal
  if (values->Mode == KeyMode::KEY_ONLY) {
    Rout = 1.0f - kTransparency;
    Gout = 1.0f - kTransparency;
    Bout = 1.0f - kTransparency;
    Alpha = 1.0f;
  }
  //all other
  else{

    Rkey = std::min(1.0f, std::max(0.0f, Rkey));
    Gkey = std::min(1.0f, std::max(0.0f, Gkey));
    Bkey = std::min(1.0f, std::max(0.0f, Bkey));

    //desaturation
    const PF_FpShort Rdesat = kProcessing * Rkey * values->Desaturation;
    const PF_FpShort Gdesat = kProcessing * Gkey * values->Desaturation;
    const PF_FpShort Bdesat = kProcessing * Bkey * values->Desaturation;
    Rout = Rin - Rdesat;
    Gout = Gin - Gdesat;
    Bout = Bin - Bdesat;

    Rout = std::min(1.0f, std::max(0.0f, Rout));
    Gout = std::min(1.0f, std::max(0.0f, Gout));
    Bout = std::min(1.0f, std::max(0.0f, Bout));

    //color restoring in most of the cases, only not for KEY only and 
    if (values->Mode == KeyMode::KEY_FOREGROUND || values->Mode == KeyMode::NO_KEY || values->Mode == KeyMode::NO_KEY_COLOR_BLENDING) {
      //color restoring 
      if (kProcessing < 1.0f && kProcessing > 0.0f) {
        const PF_FpShort factor = values->ColorReconstruction;
        const PF_FpShort inversfactor = 1.0f - factor;
        Rout = Rout * inversfactor + (Rout / (1.0f - kProcessing)) * factor;
        Gout = Gout * inversfactor + (Gout / (1.0f - kProcessing)) * factor;
        Bout = Bout * inversfactor + (Bout / (1.0f - kProcessing)) * factor;
      }

      Rout = std::min(1.0f, std::max(0.0f, Rout));
      Gout = std::min(1.0f, std::max(0.0f, Gout));
      Bout = std::min(1.0f, std::max(0.0f, Bout));
    }

    //reblend some key color 
    //keep luminance
    if (values->DesatAntiOvercomp > 0.0f) {
      const PF_FpShort factor = values->DesatAntiOvercomp;
      const float Ydesat = 0.2126f * Rdesat + 0.7152f * Gdesat + 0.0722f * Bdesat;
      const float dR = Rdesat - Ydesat;
      const float dG = Gdesat - Ydesat;
      const float dB = Bdesat - Ydesat;
      Rout += factor * dR;
      Gout += factor * dG;
      Bout += factor * dB;
    }

    //color removing
    if (values->Mode != KeyMode::NO_KEY_COLOR_BLENDING) {
      const PF_FpShort factor = kProcessing * values->RemoveToColor;
      Rout = Rout - factor * values->RemoveColor.red;
      Gout = Gout - factor * values->RemoveColor.green;
      Bout = Bout - factor * values->RemoveColor.blue;

      Rout = std::min(1.0f, std::max(0.0f, Rout));
      Gout = std::min(1.0f, std::max(0.0f, Gout));
      Bout = std::min(1.0f, std::max(0.0f, Bout));
    }

    //color blending
    if (values->Mode != KeyMode::NO_KEY_COLOR_BLENDING) {
      if (values->BlendToColor > 0.0f) {
        const PF_FpShort factor = kTransparency * values->BlendToColor;
        Rout = Rout * (1.0f - factor) + factor * values->BlendColor.red;
        Gout = Gout * (1.0f - factor) + factor * values->BlendColor.green;
        Bout = Bout * (1.0f - factor) + factor * values->BlendColor.blue;
      }
    }
    if (kKey > 0.3f && kKey < 0.35f && hairEnhance > 0.5f) {
      Logger::getInstance().println("##### ChromeErazorProcessor hairEnhance");
    }
    //in case no key only desat
    Alpha = values->Mode != KeyMode::KEY_FOREGROUND ? 1.0f : 1.0f - kTransparency;
  }
  
  out->red = Rout;
  out->green = Gout;
  out->blue = Bout;
  out->alpha = Alpha * in->alpha;

  return err;
}


//************
// RGBFromYUV 
//************
void chrome::ChromeErazorProcessor::RGBFromYUV(const PF_FpShort Y, const PF_FpShort U, const PF_FpShort V, PF_FpShort& R, PF_FpShort& G, PF_FpShort& B)  const {
  const PF_FpShort Uc = U - 128.0f / 255.0f;  // U ohne Offset
  const PF_FpShort Vc = V - 128.0f / 255.0f;  // V ohne Offset

  R = Y + 1.5748f * Vc;
  G = Y - 0.1873f * Uc - 0.4681f * Vc;
  B = Y + 1.8556f * Uc;
}

//************
// YFromRGB 
//
// 0.0 ....1.0
//************
PF_FpShort chrome::ChromeErazorProcessor::YFromRGB(const PF_FpShort R, const PF_FpShort G, const PF_FpShort B) const {
  const PF_FpShort Y = 0.2126f * R + 0.7152f * G + 0.0722f * B;
  return Y;
}

//************
// UFromRGB 
//
// 0.0 ....1.0
//************
PF_FpShort chrome::ChromeErazorProcessor::UFromRGB(const PF_FpShort R, const PF_FpShort G, const PF_FpShort B) const {
  const PF_FpShort U = -0.1146f * R - 0.3854f * G + 0.5000f * B + 128.0f / 255.0f;
  return U;
}

//************
// VFromRGB 
//
// 0.0 ....1.0
//************
PF_FpShort chrome::ChromeErazorProcessor::VFromRGB(const PF_FpShort R, const PF_FpShort G, const PF_FpShort B) const {
  const PF_FpShort V = 0.5000f * R - 0.4542f * G - 0.0458f * B + 128.0f / 255.0f;
  return V;
}

//*****************
// HELP SelectSlope
//*****************
inline float chrome::ChromeErazorProcessor::SelectSlope(const float width, const float tolerance, const float sample) const {
  if (tolerance <= 0.0f) {
    return (sample <= width) ? 1.0f : 0.0f;
  }

  float t = (sample - width) / tolerance;
  if (t < 0.0f) { t = 0.0f; }
  else if (t > 1.0f) { t = 1.0f; }

  const float s = t * t * (3.0f - 2.0f * t);
  return 1.0f - s;
}


