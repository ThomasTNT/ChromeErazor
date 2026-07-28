#include "KeySelectParam.h"

//*****************************************************************************
//*                             KeySelectParam                                *
//*                                                                           *
//*          class for the key select paramter to choose key areas            *
//*                                                                           *
//*****************************************************************************


//***********
//FlattenSize
//***********
size_t chrome::KeySelectArbData::FlattenSize() const {
  return sizeof(KeySelectArbData);
}


//*******
//Flatten
//*******
void chrome::KeySelectArbData::Flatten(void * buffer) const {
  const size_t dataSize = sizeof(KeySelectArbData);
  memcpy(buffer, this, dataSize);
}

//*********
//Unflatten
//*********
void chrome::KeySelectArbData::Unflatten(const void * buffer, KeySelectArbData& out) {
  const size_t dataSize = sizeof(KeySelectArbData);
  memcpy(&out, buffer, dataSize);
}

//*****************************************************************************
//*                             KeySelectParam                                *
//*                                                                           *
//*          class for the key select paramter to choose key areas            *
//*                                                                           *
//*****************************************************************************

//************
// constructor
//************
chrome::KeySelectParam::KeySelectParam(const std::string& name, const A_short id, const unsigned int width, const unsigned int height, const unsigned int chromaRes, const bool supervice)
  : TTAEPluginParamDiagram(name, id, width, height, supervice), ChromaRes(chromaRes),
  ButtonBackground("Background", 
                   DRAWBOT_RectF32{ static_cast<float>(width) - BUTTON_WIDTH - BUTTON_SPACE, static_cast<float>(height) - BUTTON_HEIGHT - BUTTON_SPACE, BUTTON_WIDTH, 20.0f },
                    COLOR_BLUE_ACTIVE, COLOR_BACKGROUND_ACTIVE, COLOR_INACTIVE, COLOR_BACKGROUND_INACTIVE, true),
  ButtonForeground("Foreground", 
                   DRAWBOT_RectF32{ static_cast<float>(width) - BUTTON_WIDTH - BUTTON_SPACE, static_cast<float>(height) - 2 * (BUTTON_HEIGHT + BUTTON_SPACE), BUTTON_WIDTH, BUTTON_HEIGHT },
                   COLOR_ORANGE_ACTIVE, COLOR_BACKGROUND_ACTIVE, COLOR_INACTIVE, COLOR_BACKGROUND_INACTIVE, false),
  ButtonDelete("Delete Curve", 
               DRAWBOT_RectF32{ BUTTON_SPACE, static_cast<float>(height) - BUTTON_HEIGHT - BUTTON_SPACE, BUTTON_WIDTH, BUTTON_HEIGHT },
               COLOR_RED_ACTIVE, COLOR_BACKGROUND_ACTIVE, COLOR_INACTIVE, COLOR_BACKGROUND_INACTIVE, false)
{
  ButtonBackground.OnClick = [this]() { CM_BackgroundButtonClicked(); };
  ButtonForeground.OnClick = [this]() { CM_ForegroundButtonClicked(); };
  ButtonDelete.OnClick = [this]() { CM_DeleteButtonClicked(); };
}

//*****************
// copy constructor
//*****************
chrome::KeySelectParam::KeySelectParam(const KeySelectParam& other)
  : TTAEPluginParamDiagram(other), ChromaRes(other.ChromaRes), 
    Histogram(other.Histogram), 
    BackgroundLine(other.BackgroundLine), 
    ForegroundLine(other.ForegroundLine), 
    Data(nullptr), 
    ButtonBackground(other.ButtonBackground), 
    ButtonForeground(other.ButtonForeground), 
    ButtonDelete(other.ButtonDelete), 
    Offset(other.Offset), 
    SaveMutex()                     
{
  
}

//************
// Clone
//************
std::unique_ptr<TTAEPluginParam> chrome::KeySelectParam::Clone() const {
  return std::make_unique<KeySelectParam>(*this);
}

//************
//GetChromaRes
//************
unsigned int chrome::KeySelectParam::GetChromaRes() const {
  return ChromaRes;
}

//------------------------- handle Arbitrary Data -------------------------


//***********************
// GetArbDataSize
//***********************
size_t chrome::KeySelectParam::GetArbDataSize() const {
  //we return only the static size
  //this is what AE expect to handle
  //for flattening we'll write the heap content (vector) later
  return sizeof(KeySelectArbData);
}

//*****************************************************
// CreateArbData
//
// create a viginal KeySelectArbData
// this will be out private runtime memory per instance 
//*****************************************************
PF_Err chrome::KeySelectParam::CreateArbData(void* buffer) const {
  PF_Err err = PF_Err_NONE;
  if (!buffer) return PF_Err_INTERNAL_STRUCT_DAMAGED;
  //constructor with placement new
  KeySelectArbData* keyData = new (buffer) KeySelectArbData();
  KeySelectArbData* const keyData1 = reinterpret_cast<KeySelectArbData*>(buffer);
  Logger::getInstance().println("### CreateArbData Foreground.size = " +std::to_string(keyData1->NumberOfForegroundPoints));
  LogData("chrome::KeySelectParam::CreateArbData", keyData);
  return err;
}

//************************************************************
// DisposeArbData
//
// "Free and destroy an instance of your arbitrary data type."
//************************************************************
PF_Err chrome::KeySelectParam::DisposeArbData(ArbData* data) const {
  PF_Err err = PF_Err_NONE;
  if (data) {
    KeySelectArbData* const keyData = static_cast<KeySelectArbData*>(data);
    //call destructor
    LogData("###chrome::KeySelectParam::DisposeArbData", keyData);
    keyData->~KeySelectArbData();
    Logger::getInstance().println("###chrome::KeySelectParam::DisposeArbData after destructor");
  }
  else {
    err = PF_Err_INTERNAL_STRUCT_DAMAGED;
  }
  return err;
}

//******************************************************************************
// CopyArbData
//
// "Make a copy of an existing instance. You will be passed two handles, 
// but only the source handle contains a valid instance. 
// You must create a new instance, copy the values from the source,
// and put it in the destination handle.
// If you are passed a NULL handle, create a default instance of your arb data."
//******************************************************************************
PF_Err chrome::KeySelectParam::CopyArbData(const ArbData* src, ArbData* dst) const {
  if (!src || !dst) return PF_Err_INTERNAL_STRUCT_DAMAGED;
  const KeySelectArbData* const ksad_src = static_cast<const KeySelectArbData*>(src);
  KeySelectArbData* const ksad_dst = static_cast<KeySelectArbData*>(dst);

  LogData("KeySelectParam::ArbitraryCopyFunc         SRC", src);
  //placement copyconstructor 
  new (ksad_dst) KeySelectArbData(*ksad_src);
  LogData("KeySelectParam::ArbitraryCopyFunc  DST after", dst);
  return PF_Err_NONE;
}

//***********************************************
// LoadArbData
//
// loads the persistent data into working classes
//***********************************************
PF_Err chrome::KeySelectParam::LoadArbData(ArbData* data) {
  PF_Err err = PF_Err_NONE;
  KeySelectArbData * const arbData = static_cast<KeySelectArbData*>(data);
  LogData("chrome::KeySelectParam::LoadArbData", arbData);
  if (arbData) {
    BackgroundLine.LoadData(arbData->BackgroundPoints, &arbData->NumberOfBackgroundPoints);
    ForegroundLine.LoadData(arbData->ForegroundPoints, &arbData->NumberOfForegroundPoints);
    this->Data = arbData;
    if (Data->DrawForeground) {
      ButtonDelete.SetActive(!ForegroundLine.IsEmpty());
    }
    else {
      ButtonDelete.SetActive(!BackgroundLine.IsEmpty());
    }
  }
  return err;
}

//******************
// SaveArbData
//******************
PF_Err chrome::KeySelectParam::SaveArbData(ArbData* data) const {
  PF_Err err = PF_Err_NONE;
  //nothing to do. we work on the data ptr
  KeySelectArbData * const arbData = static_cast<KeySelectArbData*>(data);
  LogData("chrome::KeySelectParam::SaveArbData", arbData);
  return err;
}

//*****************
// GetParamDataSize
//*****************
A_u_long chrome::KeySelectParam::GetFlattenDataSize() const {
  Logger::getInstance().println("#### FFFFFF KeySelectParam::GetFlattenDataSize ");
  return sizeof(KeySelectArbData);
}


//***************
// CompareArbData
//***************
PF_ArbCompareResult chrome::KeySelectParam::CompareArbData(const ArbData* lhs, const ArbData* rhs) const {
  //maybe we could implement it later. I don't see the need.
  return PF_ArbCompare_NOT_EQUAL; //this is the best guess
};


//******************************************
// InterpolateArbData
//
// unsing dummy implementation at the moment
//******************************************
PF_Err chrome::KeySelectParam::InterpolateArbData(const ArbData* dataA, const ArbData* dataB, A_FpLong fraction, ArbData* dataInter) const {
  return TTAEPluginParamDiagram::InterpolateArbData(dataA, dataB, fraction, dataInter);
}

//************************************************
// IsArbDataMemoryValid
//
// check if data are valid (for test and dev only)
//************************************************
bool chrome::KeySelectParam::IsArbDataMemoryValid(const void * const buffer) const {
  const KeySelectArbData * const arbData = reinterpret_cast<const KeySelectArbData *>(buffer);
  bool ok = true;
  if (arbData->Version != arbData->KVERSION) {
    Logger::getInstance().println("#### KeySelectParam::IsArbDataMemoryValid version is wrong: " + ttutil::StringUtil::uint2string(arbData->Version));
    ok = false;
  }
  if (arbData->NumberOfBackgroundPoints > MAX_POINTS) {
    Logger::getInstance().println("#### KeySelectParam::IsArbDataMemoryValid NumberOfBackgroundPoints is to big: " + ttutil::StringUtil::uint2string(arbData->NumberOfBackgroundPoints));
    ok = false;
  }
  if (arbData->NumberOfForegroundPoints > MAX_POINTS) {
    Logger::getInstance().println("#### KeySelectParam::IsArbDataMemoryValid NumberOfForegroundPoints is to big: " + ttutil::StringUtil::uint2string(arbData->NumberOfForegroundPoints));
    ok = false;
  }
  return ok;
}


//*********************************
// WriteValue
//
// help method for writing/flatting
//*********************************
template<typename T>
PF_Err chrome::KeySelectParam::WriteValue(char*& dst, char* end, const T& value) {
  if (dst + sizeof(T) > end) {
    Logger::getInstance().println("#### KeySelectParam::writeValue OVERFLOW " + ttutil::StringUtil::int2string(reinterpret_cast<uintptr_t>(end)));
    throw PF_Err_BAD_CALLBACK_PARAM;
  }
  memcpy(dst, &value, sizeof(T));
  dst += sizeof(T);
}

//*************************************
// ReadValue
//
// //help method for reading/deflatting
//*************************************
template<typename T>
PF_Err chrome::KeySelectParam::ReadValue(const char*& src, const char* end, T& value) {
  if (src + sizeof(T) > end) {
    throw PF_Err_BAD_CALLBACK_PARAM;
  }
  memcpy(&value, src, sizeof(T));
  src += sizeof(T);
}


//-------------------------------- work methods -------------------------------------


//*****************
//GetBackgroundLine
//*****************
const chrome::Line& chrome::KeySelectParam::GetBackgroundLine() const {
  return BackgroundLine;
}


//*****************
//GetForegroundLine
//*****************
const chrome::Line& chrome::KeySelectParam::GetForegroundLine() const {
  return ForegroundLine;
}


//*******
// Print
//*******
std::string chrome::KeySelectParam::Print() const {
  return std::string("KeySelectParam");
}


//********************************************************************
// AllocateOwnMemory
//
// this is for memory that is used inside the plugin but not persisted
//********************************************************************
PF_Err chrome::KeySelectParam::AllocateOwnMemory_dep(PF_InData	* const in_data, PF_OutData * const out_data) {
  PF_Err err = PF_Err_NONE;

  AEFX_SuiteScoper<PF_HandleSuite1> handleSuite = AEFX_SuiteScoper<PF_HandleSuite1>(in_data, kPFHandleSuite,kPFHandleSuiteVersion1, out_data);

  PF_Handle histHandle = handleSuite->host_new_handle(ChromaRes * ChromaRes * sizeof(unsigned int));
  if (histHandle) {
    Histogram.HistogramHandle = histHandle;
  }
  else {
    Histogram.HistogramHandle = nullptr;
    err = PF_Err_OUT_OF_MEMORY;
  }

  PF_Handle vecHandle = handleSuite->host_new_handle(Width * Height * sizeof(unsigned char) * 4);
  if (vecHandle) {
    Histogram.VectorscopeHandle = vecHandle;
  }
  else {
    Histogram.VectorscopeHandle = nullptr;
    err = PF_Err_OUT_OF_MEMORY;
  }

  return err;
}



//*****************************
// CalcChrominanceHist
//
// called in smart render event
//*****************************
PF_Err chrome::KeySelectParam::CalcChrominanceHist(PF_InData	* const in_data, PF_OutData * const out_data, PF_EffectWorld * const inputLayer, PF_SmartRenderExtra* extra) {

  Logger::getInstance().println("##### chrome::KeySelectParam::CalcChrominanceHist");

  PF_Err err = PF_Err_NONE;

  if (!Histogram.HistogramHandle || !Histogram.VectorscopeHandle) {
    return PF_Err_OUT_OF_MEMORY;
  }

  unsigned int * const histogram = reinterpret_cast<unsigned int*>(PF_LOCK_HANDLE(Histogram.HistogramHandle));
  memset(histogram, 0, ChromaRes*ChromaRes*sizeof(unsigned int));

  HistogramIterationContext iterationValues; 
  iterationValues.HistogramDataRef = histogram;
  iterationValues.ChromaRes = ChromaRes;


  AEFX_SuiteScoper<PF_WorldSuite2> worldSuite = AEFX_SuiteScoper<PF_WorldSuite2>(in_data, kPFWorldSuite, kPFWorldSuiteVersion2, out_data);
  PF_PixelFormat format = PF_PixelFormat_INVALID;
  ERR(worldSuite->PF_GetPixelFormat(inputLayer, &format));

 
  switch (format) {
    //8 bit
    case (PF_PixelFormat_ARGB32): {
      PF_EffectWorld tempWorld;
      AEFX_CLR_STRUCT(tempWorld);
      worldSuite->PF_NewWorld(in_data->effect_ref, inputLayer->width, inputLayer->height, false, PF_PixelFormat_ARGB32, &tempWorld);
      AEFX_SuiteScoper<PF_Iterate8Suite2> iterateSuite(in_data, kPFIterate8Suite, kPFIterate8SuiteVersion2, out_data);
      AEFX_SuiteScoper<PF_Sampling8Suite1> samplingSuite(in_data, kPFSampling8Suite, kPFSampling8SuiteVersion1, out_data);
      iterateSuite->iterate(in_data,
                            0,
                            inputLayer->height,
                            inputLayer,
                            nullptr,
                            const_cast<void*>(static_cast<const void*>(&iterationValues)),
                            CalcHistogrammPixel8,
                            &tempWorld);
      worldSuite->PF_DisposeWorld(in_data->effect_ref, &tempWorld);
      break;
    }
    //16 bit
    case (PF_PixelFormat_ARGB64): {
      PF_EffectWorld tempWorld;
      AEFX_CLR_STRUCT(tempWorld);
      worldSuite->PF_NewWorld(in_data->effect_ref, inputLayer->width, inputLayer->height, false, PF_PixelFormat_ARGB64, &tempWorld);
      AEFX_SuiteScoper<PF_Sampling16Suite1> samplingSuite(in_data, kPFSampling16Suite, kPFSampling16SuiteVersion1, out_data);
      AEFX_SuiteScoper<PF_Iterate16Suite2> iterateSuite(in_data, kPFIterate16Suite, kPFIterate16SuiteVersion2, out_data);
      iterateSuite->iterate(in_data,
                            0,
                            inputLayer->height,
                            inputLayer,
                            nullptr,
                            const_cast<void*>(static_cast<const void*>(&iterationValues)),
                            CalcHistogrammPixel16,
                            &tempWorld);
      worldSuite->PF_DisposeWorld(in_data->effect_ref, &tempWorld);
      break;
    }
    //float
    case (PF_PixelFormat_ARGB128): {
      PF_EffectWorld tempWorld;
      AEFX_CLR_STRUCT(tempWorld);
      worldSuite->PF_NewWorld(in_data->effect_ref, inputLayer->width, inputLayer->height, false, PF_PixelFormat_ARGB128, &tempWorld);
      AEFX_SuiteScoper<PF_IterateFloatSuite2> iterateSuite(in_data, kPFIterateFloatSuite, kPFIterateFloatSuiteVersion2, out_data);
      AEFX_SuiteScoper<PF_SamplingFloatSuite1> samplingSuite(in_data, kPFSamplingFloatSuite, kPFSamplingFloatSuiteVersion1, out_data);
      iterateSuite->iterate(in_data,
                            0,
                            inputLayer->height,
                            inputLayer,
                            nullptr,
                            const_cast<void*>(static_cast<const void*>(&iterationValues)),
                            CalcHistogrammPixel32,
                            &tempWorld);
      worldSuite->PF_DisposeWorld(in_data->effect_ref, &tempWorld);
      break;
    }
    default:
      err = PF_Err_BAD_CALLBACK_PARAM;
      break;
  }

  //getting maxvalue
  Histogram.HistogramMax = 1;
  for (unsigned int v = 0; v < ChromaRes; v++) {
    for (unsigned int u = 0; u < ChromaRes; u++) {
      if (histogram[u + v * ChromaRes] > Histogram.HistogramMax) Histogram.HistogramMax = histogram[u + v * ChromaRes];
    }
  }

  //----- render image -----
  unsigned char * const vectorscope = reinterpret_cast<unsigned char*>(PF_LOCK_HANDLE(Histogram.VectorscopeHandle));
  const float scalefactor = CalcChromaImageScale(0.999f, 0.05f, Histogram.HistogramMax, histogram);
  
  const std::pair<float, float> xyred = XYfromRGB(255, 0, 0);
  const std::pair<float, float> xymag = XYfromRGB(255, 0, 255);
  const std::pair<float, float> xyblue = XYfromRGB(0, 0, 255);
  const std::pair<float, float> xycyan = XYfromRGB(0, 255, 255);
  const std::pair<float, float> xygreen = XYfromRGB(0, 255, 0);
  const std::pair<float, float> xyyel = XYfromRGB(255, 255, 0);
  const std::pair<float, float> xygray = XYfromRGB(128, 128, 128);

  float s, t;
  float r, g, b;
  for (unsigned int y = 0; y < Height; ++y) {
    const unsigned int v = (Height - y - 1) * ChromaRes / Height;
    for (unsigned int x = 0; x < Width; ++x) {
      const unsigned int u = x * ChromaRes / Width;

      const unsigned int currNumber = histogram[u + v * ChromaRes];
      if (currNumber > 0) {
        const float value = 1.0f + log10(static_cast<float>(histogram[u + v * ChromaRes]) / static_cast<float>(Histogram.HistogramMax)) / scalefactor;
        const PF_Pixel color = GetChromaHistPixelColor(value);
        vectorscope[(x + Width * y) * 4 + 0] = color.red;
        vectorscope[(x + Width * y) * 4 + 1] = color.green;
        vectorscope[(x + Width * y) * 4 + 2] = color.blue;
        vectorscope[(x + Width * y) * 4 + 3] = color.alpha;
      }
      else {

        // gray - red - yellow
        if (IsInTriangle(xygray, xyred, xyyel, static_cast<float>(x), static_cast<float>(y), s, t)) {
          InterpolateColor(0.5f, 128.0f, 128.0f, 128.0f, 255.0f, 0.0f, 0.0f, 255.0f, 255.0f, 0.0f, s, t, r, g, b);
        }
        // gray - yellow - green
        else if (IsInTriangle(xygray, xyyel, xygreen, static_cast<float>(x), static_cast<float>(y), s, t)) {
          InterpolateColor(0.5f, 128.0f, 128.0f, 128.0f, 255.0f, 255.0f, 0.0f, 0.0f, 255.0f, 0.0f, s, t, r, g, b);
        }
        // gray - green - cyan
        else if (IsInTriangle(xygray, xygreen, xycyan, static_cast<float>(x), static_cast<float>(y), s, t)) {
          InterpolateColor(0.5f, 128.0f, 128.0f, 128.0f, 0.0f, 255.0f, 0.0f, 0.0f, 255.0f, 255.0f, s, t, r, g, b);
        }
        // gray - cyan - blue
        else if (IsInTriangle(xygray, xycyan, xyblue, static_cast<float>(x), static_cast<float>(y), s, t)) {
          InterpolateColor(0.5f, 128.0f, 128.0f, 128.0f, 0.0f, 255.0f, 255.0f, 0.0f, 0.0f, 255.0f, s, t, r, g, b);
        }
        // gray - blue - magenta
        else if (IsInTriangle(xygray, xyblue, xymag, static_cast<float>(x), static_cast<float>(y), s, t)) {
          InterpolateColor(0.5f, 128.0f, 128.0f, 128.0f, 0.0f, 0.0f, 255.0f, 255.0f, 0.0f, 255.0f, s, t, r, g, b);
        }
        // gray - magenta - red
        else if (IsInTriangle(xygray, xymag, xyred, static_cast<float>(x), static_cast<float>(y), s, t)) {
          InterpolateColor(0.5f, 128.0f, 128.0f, 128.0f, 255.0f, 0.0f, 255.0f, 255.0f, 0.0f, 0.0f, s, t, r, g, b);
        }
        else {
          r = 0.0f;
          g = 0.0f;
          b = 0.0f;
        }
        
        vectorscope[(x + Width * y) * 4 + 0] = static_cast<A_u_char>(r);
        vectorscope[(x + Width * y) * 4 + 1] = static_cast<A_u_char>(g);
        vectorscope[(x + Width * y) * 4 + 2] = static_cast<A_u_char>(b);
        vectorscope[(x + Width * y) * 4 + 3] = 255;
      }
    }
  }

  PF_UNLOCK_HANDLE(Histogram.VectorscopeHandle);
  PF_UNLOCK_HANDLE(Histogram.HistogramHandle);

  Logger::getInstance().println("##### chrome::KeySelectParam::CalcChrominanceHist end");

  return err;
}


//***************************
// TransformPixelNormal8
//
// wrapper for TransformPixel
//***************************
PF_Err chrome::KeySelectParam::CalcHistogrammPixel8(void* interationValues, A_long x, A_long y, PF_Pixel* in, PF_Pixel* out) {
  
  HistogramIterationContext * const values = static_cast<HistogramIterationContext*>(interationValues);

  unsigned int Y = static_cast<unsigned int>(0.2126 * in->red + 0.7152 * in->green + 0.0722 * in->blue);
  unsigned int U = static_cast<unsigned int>(-0.1146 * in->red - 0.3854 * in->green + 0.5000 * in->blue + 128.0);
  unsigned int V = static_cast<unsigned int>(0.5000 * in->red - 0.4542 * in->green - 0.0458 * in->blue + 128.0);

  U = std::min(255U, std::max(0U, U));
  V = std::min(255U, std::max(0U, V));

  values->HistogramDataRef[U + V * values->ChromaRes]++;

  return PF_Err_NONE;
}

//***************************
// TransformPixelNormal16
//
// wrapper for TransformPixel
//***************************
PF_Err chrome::KeySelectParam::CalcHistogrammPixel16(void* interationValues, A_long x, A_long y, PF_Pixel16* in, PF_Pixel16* out) {
  PF_Pixel pixel8;
  PF_Pixel pixel8out; //not used
  pixel8.blue = static_cast<A_u_char>((static_cast<float>(in->blue) / PF_MAX_CHAN16) * PF_MAX_CHAN8);
  pixel8.green = static_cast<A_u_char>((static_cast<float>(in->green) / PF_MAX_CHAN16) * PF_MAX_CHAN8);
  pixel8.red = static_cast<A_u_char>((static_cast<float>(in->red) / PF_MAX_CHAN16) * PF_MAX_CHAN8);
  pixel8.alpha = static_cast<A_u_char>((static_cast<float>(in->alpha) / PF_MAX_CHAN16) * PF_MAX_CHAN8);
  return CalcHistogrammPixel8(interationValues, x, y, &pixel8, &pixel8out);
}

//***************************
// TransformPixelNormal32
//
// wrapper for TransformPixel
//***************************
PF_Err chrome::KeySelectParam::CalcHistogrammPixel32(void* interationValues, A_long x, A_long y, PF_PixelFloat* in, PF_PixelFloat* out) {
  PF_Pixel pixel8;
  PF_Pixel pixel8out; //not used
  pixel8.blue = static_cast<A_u_char>(in->blue * PF_MAX_CHAN8);
  pixel8.green = static_cast<A_u_char>(in->green * PF_MAX_CHAN8);
  pixel8.red = static_cast<A_u_char>(in->red * PF_MAX_CHAN8);
  pixel8.alpha = static_cast<A_u_char>(in->alpha * PF_MAX_CHAN8);
  return CalcHistogrammPixel8(interationValues, x, y, &pixel8, &pixel8out);
}

//*****************************
// Draw
//
// drawing called by draw event
//*****************************
PF_Err chrome::KeySelectParam::Draw(PF_InData * const in_data, PF_OutData * const out_data, PF_EventExtra	* const event_extra) {
  Logger::getInstance().println("##### chrome::KeySelectParam::Draw");

  PF_Err err = PF_Err_NONE;

  std::lock_guard<std::mutex> lock(SaveMutex);
  
  AEFX_SuiteScoper<PF_EffectCustomUISuite1> effectCustomUISuite = AEFX_SuiteScoper<PF_EffectCustomUISuite1>(in_data, kPFEffectCustomUISuite, kPFEffectCustomUISuiteVersion1, out_data);
  DRAWBOT_DrawRef drawingRef = nullptr;
  effectCustomUISuite.get()->PF_GetDrawingReference(event_extra->contextH, &drawingRef);

  AEFX_SuiteScoper<DRAWBOT_DrawbotSuite1> drawbotSuite(in_data, kDRAWBOT_DrawSuite, kDRAWBOT_DrawSuite_Version1, out_data);
  DRAWBOT_SurfaceRef surfaceRef = nullptr;
  drawbotSuite->GetSurface(drawingRef, &surfaceRef);
  DRAWBOT_SupplierRef supplierRef = nullptr;
  drawbotSuite->GetSupplier(drawingRef, &supplierRef);

  AEFX_SuiteScoper<DRAWBOT_SurfaceSuite1> surfaceSuite(in_data, kDRAWBOT_SurfaceSuite, kDRAWBOT_SurfaceSuite_Version2, out_data);
  DRAWBOT_Rect32 rect;
  surfaceSuite->GetClipBounds(surfaceRef, &rect);
  Offset = { static_cast<float>(rect.left), static_cast<float>(rect.top) };
  Logger::getInstance().println("#####SSSSSS Surface bounds: " + std::to_string(rect.left) + ", " + std::to_string(rect.top) + ", " + std::to_string(rect.width) + ", " + std::to_string(rect.height));


  AEFX_SuiteScoper<DRAWBOT_SupplierSuite1> supplierSuite(in_data, kDRAWBOT_SupplierSuite, kDRAWBOT_SupplierSuite_Version1, out_data);

  if (Histogram.HistogramHandle) {

    //create and draw vectorscope image (out of the prerendered
    DRAWBOT_ImageRef imageRef;
    unsigned char * const vectorscope = reinterpret_cast<unsigned char*>(PF_LOCK_HANDLE(Histogram.VectorscopeHandle));
    void * imageBuffer = reinterpret_cast<void*>(vectorscope);
    supplierSuite->NewImageFromBuffer(supplierRef, Width, Height, Width * 4, kDRAWBOT_PixelLayout_32ARGB_Straight, imageBuffer, &imageRef);

    DRAWBOT_PointF32 origin = { static_cast<float>(rect.left), static_cast<float>(rect.top) };
    surfaceSuite->DrawImage(surfaceRef, imageRef, &origin, 1.0f);

    ERR(supplierSuite->ReleaseObject(reinterpret_cast<DRAWBOT_ObjectRef>(imageRef)));
    PF_UNLOCK_HANDLE(Histogram.VectorscopeHandle);

  }
  else {
    DrawText(supplierSuite, surfaceSuite, supplierRef, surfaceRef, "calculating ...", static_cast<float>(Width/2 + rect.left), static_cast<float>(Height/2 + rect.top), 16.0f, COLOR_BLUE_ACTIVE);
  }

  AEFX_SuiteScoper<DRAWBOT_PathSuite1> pathSuite(in_data, kDRAWBOT_PathSuite, kDRAWBOT_PathSuite_Version1, out_data);

  ERR(DrawFrame(supplierSuite, surfaceSuite, pathSuite, supplierRef, surfaceRef, rect));
  DrawBackGroundLine(supplierSuite, surfaceSuite, pathSuite, supplierRef, surfaceRef);
  DrawForeGroundLine(supplierSuite, surfaceSuite, pathSuite, supplierRef, surfaceRef);

  ButtonBackground.Draw(supplierSuite, surfaceSuite, pathSuite, supplierRef, surfaceRef, Offset);
  ButtonForeground.Draw(supplierSuite, surfaceSuite, pathSuite, supplierRef, surfaceRef, Offset);
  ButtonDelete.Draw(supplierSuite, surfaceSuite, pathSuite, supplierRef, surfaceRef, Offset);

  //draw color text
  DRAWBOT_ColorRGBA diagramTextColor;
  diagramTextColor.red = 0.7f;
  diagramTextColor.green = 0.7f;
  diagramTextColor.blue = 0.7f;
  diagramTextColor.alpha = 1.0f;

  Logger::getInstance().println("##### chrome::KeySelectParam::Draw ende : " + ttutil::StringUtil::int2string(err));
  
  return err;
}


//*****************************
// DrawFrame
//*****************************
PF_Err chrome::KeySelectParam::DrawFrame(AEFX_SuiteScoper<DRAWBOT_SupplierSuite1>& supplierSuite,
                                         AEFX_SuiteScoper<DRAWBOT_SurfaceSuite1>& surfaceSuite,
                                         AEFX_SuiteScoper<DRAWBOT_PathSuite1> pathSuite,
                                         DRAWBOT_SupplierRef supplierRef,
                                         DRAWBOT_SurfaceRef surfaceRef,
                                         const DRAWBOT_Rect32& rect)
{
  PF_Err err = PF_Err_NONE;

  //draw frame
  DRAWBOT_ColorRGBA color;
  color.red = 0.7f;
  color.green = 0.7f;
  color.blue = 0.7f;
  color.alpha = 1.0f;

  DRAWBOT_PenRef penRef;
  supplierSuite->NewPen(supplierRef, &color, 2.0f, &penRef);

  DRAWBOT_PathRef pathFrame;
  supplierSuite->NewPath(supplierRef, &pathFrame);
  pathSuite->MoveTo(pathFrame, static_cast<float>(rect.left), static_cast<float>(rect.top));
  pathSuite->LineTo(pathFrame, static_cast<float>(rect.left + Width), static_cast<float>(rect.top));
  pathSuite->LineTo(pathFrame, static_cast<float>(rect.left + Width), static_cast<float>(rect.top + Height));
  pathSuite->LineTo(pathFrame, static_cast<float>(rect.left), static_cast<float>(rect.top + Height));
  pathSuite->LineTo(pathFrame, static_cast<float>(rect.left), static_cast<float>(rect.top));

  surfaceSuite->StrokePath(surfaceRef, penRef, pathFrame);

  DRAWBOT_PathRef pathCross;
  supplierSuite->NewPath(supplierRef, &pathCross);
  pathSuite->MoveTo(pathCross, static_cast<float>(rect.left + Width / 2), static_cast<float>(rect.top));
  pathSuite->LineTo(pathCross, static_cast<float>(rect.left + Width / 2), static_cast<float>(rect.top + Height));
  pathSuite->MoveTo(pathCross, static_cast<float>(rect.left), static_cast<float>(rect.top + Height / 2));
  pathSuite->LineTo(pathCross, static_cast<float>(rect.left + Width), static_cast<float>(rect.top + Height / 2));

  surfaceSuite->StrokePath(surfaceRef, penRef, pathCross);

  ERR(supplierSuite->ReleaseObject(reinterpret_cast<DRAWBOT_ObjectRef>(pathCross)));
  ERR(supplierSuite->ReleaseObject(reinterpret_cast<DRAWBOT_ObjectRef>(pathFrame)));
  ERR(supplierSuite->ReleaseObject(reinterpret_cast<DRAWBOT_ObjectRef>(penRef)));

  return err;

}

//*****************************
// DrawBackGroundLine
//*****************************
PF_Err chrome::KeySelectParam::DrawBackGroundLine(AEFX_SuiteScoper<DRAWBOT_SupplierSuite1>& supplierSuite,
                                                  AEFX_SuiteScoper<DRAWBOT_SurfaceSuite1>& surfaceSuite,
                                                  AEFX_SuiteScoper<DRAWBOT_PathSuite1> pathSuite,
                                                  DRAWBOT_SupplierRef supplierRef,
                                                  DRAWBOT_SurfaceRef surfaceRef)
{
  return DrawLine(supplierSuite, surfaceSuite, pathSuite, supplierRef, surfaceRef, COLOR_LINE_BACKGOUND, BackgroundLine);
}

//*****************************
// DrawForeGroundLine
//*****************************
PF_Err chrome::KeySelectParam::DrawForeGroundLine(AEFX_SuiteScoper<DRAWBOT_SupplierSuite1>& supplierSuite,
                                                  AEFX_SuiteScoper<DRAWBOT_SurfaceSuite1>& surfaceSuite,
                                                  AEFX_SuiteScoper<DRAWBOT_PathSuite1> pathSuite,
                                                  DRAWBOT_SupplierRef supplierRef,
                                                  DRAWBOT_SurfaceRef surfaceRef)
{
  return DrawLine(supplierSuite, surfaceSuite, pathSuite, supplierRef, surfaceRef, COLOR_LINE_FOREGOUND, ForegroundLine);
}

//*****************************
// DrawBackGroundLine
//*****************************
PF_Err chrome::KeySelectParam::DrawLine(AEFX_SuiteScoper<DRAWBOT_SupplierSuite1>& supplierSuite,
                                        AEFX_SuiteScoper<DRAWBOT_SurfaceSuite1>& surfaceSuite,
                                        AEFX_SuiteScoper<DRAWBOT_PathSuite1> pathSuite,
                                        DRAWBOT_SupplierRef supplierRef,
                                        DRAWBOT_SurfaceRef surfaceRef,
                                        DRAWBOT_ColorRGBA color, 
                                        const Line& line)
{
  PF_Err err = PF_Err_NONE;

  DRAWBOT_PenRef penRef;
  supplierSuite->NewPen(supplierRef, &color, 2.0f, &penRef);

  DRAWBOT_PathRef pathLine;
  supplierSuite->NewPath(supplierRef, &pathLine);

  const PointData* const points = line.GetPoints();
  if (points) {
    const unsigned int numberOfPoints = line.Length();
    for (unsigned int i = 0; i < numberOfPoints; ++i) {
      const PointData& currPoint = points[i];
      const PointData& nextPoint = points[(i + 1) % numberOfPoints];
      pathSuite->MoveTo(pathLine, XDrawFromU(currPoint.X), YDrawFromV(currPoint.Y));
      pathSuite->LineTo(pathLine, XDrawFromU(nextPoint.X), YDrawFromV(nextPoint.Y));
      if (currPoint.Active) {
        DRAWBOT_PathRef pathPoint;
        ERR(supplierSuite->NewPath(supplierRef, &pathPoint));
        DRAWBOT_PointF32 center;
        center.x = XDrawFromU(currPoint.X);
        center.y = YDrawFromV(currPoint.Y);
        ERR(pathSuite->AddArc(pathPoint, &center, 2.0f, 0.0f, 360.0f));
        ERR(surfaceSuite->StrokePath(surfaceRef, penRef, pathPoint));
        ERR(supplierSuite->ReleaseObject(reinterpret_cast<DRAWBOT_ObjectRef>(pathPoint)));
      }
    }
  }

  surfaceSuite->StrokePath(surfaceRef, penRef, pathLine);

  ERR(supplierSuite->ReleaseObject(reinterpret_cast<DRAWBOT_ObjectRef>(pathLine)));
  ERR(supplierSuite->ReleaseObject(reinterpret_cast<DRAWBOT_ObjectRef>(penRef)));

  return err;
}


//************************************************************************
// CalcChromaImageScale
//
// calculates the best scaling factor for rendering with RenderChromaImage
//************************************************************************
float chrome::KeySelectParam::CalcChromaImageScale(float percent, float value, const unsigned int histogramMax, const unsigned int * const histogram) {

  //nothing to scale when there is only one. 
  if (histogramMax <= 1) return 1.0f;

  //clipping
  if (percent <= 0.01f) percent = 0.01f;
  if (percent > 1.0f) percent = 1.0f;
  if (value < 0.0f) value = 0.0f;
  if (value > 0.99f) value = 0.99f;

  //set default returnvalue 
  float scale = 5.0;

  const unsigned int RESOLUTION = 100;
  unsigned int distribution[RESOLUTION];
  
  const float log10histogrammax = log10(static_cast<float>(histogramMax));

  const float distscale = histogramMax > 10 ? static_cast<float>(RESOLUTION - 1) / log10histogrammax : 1;
  for (unsigned int i = 0; i < RESOLUTION; i++) distribution[i] = 0;

  unsigned int count = 0;
  for (unsigned int v = 0; v < ChromaRes; v++) {
    for (unsigned int u = 0; u < ChromaRes; u++) {
      //count actual value if greater than 0
      const unsigned int vint = histogram[u + v * ChromaRes];
      if (vint > 0) {
        ++count;
        //0...log10(HistogrammMax)  (HistogrammMax -> 0, 1 -> log10(HistogrammMax)
        float v = log10histogrammax / static_cast<float>(vint);
        if (v < 0) v = 0;
        //sort into classification
        ++distribution[int(v * distscale)];
      }
    }
  }

  //add until percent is reached  
  int sum = 0;
  unsigned int i;
  for (i = 0; i < RESOLUTION; i++) {
    sum += distribution[i];
    if (sum > (percent * count)) {
      const float v = static_cast<float>(i + 1) / distscale;
      scale = v / (1 - value);
      break;
    }
  }
  //not found yet?
  if (i == RESOLUTION) {
    //set scale so that even points with one pixel are above (viewing value)
    scale = log10histogrammax / (1 - value);
  }
 
  return scale;
}

//***************************************
// GetChromaHistPixelColor
//
// gets the color of this histogram value
//***************************************
PF_Pixel chrome::KeySelectParam::GetChromaHistPixelColor(const float value) {
  
  PF_Pixel color = { 0, 0, 0, 0 };

  if (value > 0.0f) {

    float r, g, b;
    
    //red
    if      (value <= 0.0625f) r = (value / 0.0625f) * 0.78f;                    //black - violett
    else if (value < 0.1875f)  r = ((0.1875f - value) / 0.125f) * 0.78f;         //violett - blue
    else if (value <= 0.4375f) r = 0.0f;                                         //blue - cyan - green
    else if (value < 0.5625f)  r = (value - 0.4375f) / 0.125f;                   //gree - yellow
    else                       r = 1.0f;                                         //yellow - orange - red - rose
    //green
    if      (value <= 0.1875f) g = 0.0f;                                         //black - violett - blue
    else if (value < 0.3125f)  g = (value - 0.1875f) / 0.125f;                   //blue - cyan
    else if (value <= 0.5625f) g = 1.0f;                                         //cyan - green - yellow
    else if (value < 0.6875f)  g = ((0.6875f - value) / 0.125f) * 0.45f + 0.55f; //yellow - orange
    else if (value < 0.8125f)  g = ((0.8125f - value) / 0.125f) * 0.55f;         //orange - red
    else                       g = ((value - 0.8125f) / 0.0625f) * 0.59f;        //red - rose
    //blue 
    if       (value < 0.0625f) b = value / 0.0625f;                              //black - violett
    else if (value <= 0.3125f) b = 1.0f;                                         //violett - blue - cyan
    else if (value < 0.4375f)  b = (0.4375f - value) / 0.125f;                   //cyan - green
    else if (value <= 0.8125f) b = 0.0f;                                         //green - yellow - orange - red
    else                       b = ((value - 0.8125f) / 0.0625f) * 0.59f;        //red - rose

    color.red = static_cast<A_u_char>(r * PF_MAX_CHAN8);
    color.green = static_cast<A_u_char>(g * PF_MAX_CHAN8);
    color.blue = static_cast<A_u_char>(b * PF_MAX_CHAN8);
    color.alpha = PF_MAX_CHAN8;
  }

  return color;
}


//***************************************
// GetChromaHistPixelColor
//
// gets the color of this histogram value
//***************************************
std::pair<float, float> chrome::KeySelectParam::XYfromRGB(const float r, const float g, const float b) {
  const std::pair<float, float> uv = UVfromRGB(r, g, b);
  return XYfromUV(uv.first, uv.second);
}

//***************************************
// UVfromRGB
//
// RGB (0...255) -> UV (0...ChromaRes-1)
//***************************************
std::pair<float, float> chrome::KeySelectParam::UVfromRGB(const float r, const float g, const float b) {
  float U = -0.1146f * r - 0.3854f * g + 0.5000f * b + 128.0f;
  float V = 0.5000f * r - 0.4542f * g - 0.0458f * b + 128.0f;

  // Clamp to [0, 255] just in case
  if (U < 0.0f) U = 0.0f; else if (U > 255.0f) U = 255.0f;
  if (V < 0.0f) V = 0.0f; else if (V > 255.0f) V = 255.0f;

  const float scale = (ChromaRes - 1) / 255.0f;
  U *= scale;
  V *= scale;

  return { U, V };
}


//***************************************
// UVfromRGB
//
// UV (0...ChromaRes-1) -> XY 
//***************************************
std::pair<float, float> chrome::KeySelectParam::XYfromUV(float U, float V) {
  float xScale = (Width - 1.0f) / (ChromaRes - 1.0f);
  float yScale = (Height - 1.0f) / (ChromaRes - 1.0f);
  return { U * xScale, Height - 1.0f - V * yScale };
}

//**********************************************************************************
// XDrawFromU
//
// conversion method directly to view coodinates (mouse click, line drawing) to U, V  
//**********************************************************************************
float chrome::KeySelectParam::XDrawFromU(const float u) {
  const float xScale = (Width - 1.0f) / (ChromaRes - 1.0f);
  return u * xScale + Offset.x;
}


//**********************************************************************************
// float chrome::KeySelectParam::YDrawFromV(const float v) {

//
// conversion method directly to view coodinates (mouse click, line drawing) to U, V  
//**********************************************************************************
float chrome::KeySelectParam::YDrawFromV(const float v) {
  const float yScale = (Height - 1.0f) / (ChromaRes - 1.0f);
  return Height - 1.0f - v * yScale + Offset.y;
}


//**********************************************************************************
// UFromXDraw
//
// conversion method directly from view coodinates (mouse click, line drawing) to U, V  
//**********************************************************************************
float chrome::KeySelectParam::UFromXDraw(const float xdraw) {
  const float xScale = (Width - 1.0f) / (ChromaRes - 1.0f);
  return (xdraw - Offset.x) / xScale;
}


//**********************************************************************************
// VFromYDraw
//
// conversion method directly from view coodinates (mouse click, line drawing) to U, V  
//**********************************************************************************
float chrome::KeySelectParam::VFromYDraw(const float ydraw) {
  const float yScale = (Height - 1.0f) / (ChromaRes - 1.0f);
  return (Height - 1.0f - (ydraw - Offset.y)) / yScale;
}


//******************************************************
// HELPFUNCTION used by CalcChrominanceHist
// checks if a given point (x,y) is inside the triangle
//******************************************************
bool chrome::KeySelectParam::IsInTriangle(const std::pair<float, float>& p0, const std::pair<float, float>& p1, const std::pair<float, float>& p2, float x, float y, float& s, float& t) {
  const float a = p1.first - p0.first;
  const float b = p2.first - p0.first;
  const float c = x - p0.first;
  const float d = p1.second - p0.second;
  const float e = p2.second - p0.second;
  const float f = y - p0.second;
  const float D = a * e - b * d;
 
  s = (c*e - b * f) / D;
  t = (a*f - c * d) / D;
  return (s >= 0) && (t >= 0) && ((s + t) <= 1.01);
}


//***************************************************************
// HELPFUNCTION used by CalcChrominanceHist
// returns the interpolated color between three points with color 
//***************************************************************
void chrome::KeySelectParam::InterpolateColor(float factor,
                                              float r0, float g0, float b0,
                                              float r1, float g1, float b1,
                                              float r2, float g2, float b2,
                                              float s, float t,
                                              float &r, float &g, float &b)
{
  r = (r0 + s * (r1 - r0) + t * (r2 - r0)) * factor;
  g = (g0 + s * (g1 - g0) + t * (g2 - g0)) * factor;
  b = (b0 + s * (b1 - b0) + t * (b2 - b0)) * factor;
}


//******************************
// Click
//******************************
PF_Err chrome::KeySelectParam::Click(PF_InData * const in_data, PF_OutData * const out_data, PF_EventExtra	* const event_extra) {
  PF_Err err = PF_Err_NONE;

  const A_long x = event_extra->u.do_click.screen_point.x;
  const A_long y = event_extra->u.do_click.screen_point.y;

  //interpret it as a click on a button
  if (ButtonBackground.Click(x, y)) return err;
  if (ButtonForeground.Click(x, y)) return err;
  if (ButtonDelete.Click(x, y)) return err;
  
  const bool shift = event_extra->u.do_click.modifiers & PF_Mod_SHIFT_KEY;
  const bool alt = event_extra->u.do_click.modifiers & PF_Mod_OPT_ALT_KEY;

  //else uses this point to draw a line
  //coordinates are stored in U,V (0...255)
  std::lock_guard<std::mutex> lock(SaveMutex);
  if (Data->DrawForeground) {
    ERR(HandleLineClick(UFromXDraw(static_cast<float>(x)), VFromYDraw(static_cast<float>(y)), shift, alt, ForegroundLine));
  }
  else {
    ERR(HandleLineClick(UFromXDraw(static_cast<float>(x)), VFromYDraw(static_cast<float>(y)), shift, alt, BackgroundLine));
  }

  if (!err) {
    event_extra->evt_out_flags = PF_EO_HANDLED_EVENT | PF_EO_ALWAYS_UPDATE | PF_OutFlag_REFRESH_UI;
    event_extra->u.do_click.send_drag = true;
  }
  return err;
}

//****************
// HandleLineClick
//****************
PF_Err chrome::KeySelectParam::HandleLineClick(const float u, const float v, const bool shift, const bool alt, Line& line) {

  PF_Err err = PF_Err_NONE;

  LineModus modus = line.GetModus();

  //shift and alt deletes the nearest point
  if (shift && alt) {
    line.ActivatePoint(u, v);
    line.DelPoint();
    if (line.Length() > 0) {
      line.SetModus(INSERT);
      ButtonDelete.SetActive(true);
    }
    else {
      line.SetModus(ADD);
      ButtonDelete.SetActive(false);
    }
    return err;
  }

  //in case shift, we switch in select mode, except we are already in move mode
  if (shift) {
    if (modus != MOVE && !line.IsEmpty()) {
      line.SetModus(SELECT);
      modus = line.GetModus();
    }
  }

  LineModus nextModus = ADD;
  switch (modus) {
    case ADD:
      //normal mode, we add the point to the end
      line.AddPoint(u, v);
      //we keep in add modus
      nextModus = ADD; 
      break;
    case SELECT: 
      //we select the nearest point
      line.ActivatePoint(u, v);
      //next click moves the point
      nextModus = MOVE;
      break;
    case MOVE:
      //we set the nearest point to new position
      line.EditPoint(u, v);
      //after this we switch to insert mode
      nextModus = INSERT;
      break;
    case INSERT:
      //we insert and keep in insert
      line.InsPoint(u, v);
      nextModus = INSERT;
      break;
  }

  line.SetModus(nextModus);

  //its always active now
  ButtonDelete.SetActive(true);

  return err;
}



//***************************
// CM_BackgroundButtonClicked
//***************************
void chrome::KeySelectParam::CM_BackgroundButtonClicked() {
  Data->DrawForeground = false;
  ButtonBackground.SetActive(true);
  ButtonForeground.SetActive(false);
  ForegroundLine.SetModus(BackgroundLine.Length() > 0 ? INSERT : ADD);
  ButtonDelete.SetActive(!BackgroundLine.IsEmpty());
}

//***************************
// CM_ForegroundButtonClicked
//***************************
void chrome::KeySelectParam::CM_ForegroundButtonClicked() {
  Data->DrawForeground = true;
  ButtonBackground.SetActive(false);
  ButtonForeground.SetActive(true);
  BackgroundLine.SetModus(BackgroundLine.Length() > 0 ? INSERT : ADD);
  ButtonDelete.SetActive(!ForegroundLine.IsEmpty());
}

//***********************
// CM_DeleteButtonClicked
//***********************
void chrome::KeySelectParam::CM_DeleteButtonClicked() {
  std::lock_guard<std::mutex> lock(SaveMutex);
  if (Data->DrawForeground) {
    ForegroundLine.DeleteAllPoints();
  }
  else {
    BackgroundLine.DeleteAllPoints();
  }
  ButtonDelete.SetActive(false);
}




//*************************************
// LogData
//
// //help method for reading/deflatting
//*************************************
void chrome::KeySelectParam::LogData(const std::string& subject, const ArbData* const data) const {
  if (!data ) {
    Logger::getInstance().println("############# LogData (" + subject + "): data is null or size is zero.");
    return;
  }
  const KeySelectArbData* const ksad = static_cast<const KeySelectArbData*>(data);
  const size_t backgroundPoints = ksad->NumberOfBackgroundPoints;
  const size_t foregroundPoints = ksad->NumberOfForegroundPoints;

  Logger::getInstance().println("############# LogData(" + subject + " background: " + ttutil::StringUtil::uint2string(static_cast<unsigned int>(backgroundPoints)) + " foreground: " + ttutil::StringUtil::uint2string(static_cast<unsigned int>(foregroundPoints)));

 
}