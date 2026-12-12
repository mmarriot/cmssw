#include "FWCore/Framework/interface/MakerMacros.h"
#include "SimGeneral/MixingModule/interface/DigiAccumulatorMixModFactory.h"
#include "SimCalorimetry/HGCalSimProducers/plugins/HGCDigiProducer.h"
#include "FWCore/AbstractServices/interface/RandomNumberGenerator.h"
#include "FWCore/Framework/interface/stream/EDProducer.h"
#include "FWCore/Framework/interface/Event.h"
#include "FWCore/ServiceRegistry/interface/Service.h"
#include "FWCore/Utilities/interface/Exception.h"
#include "FWCore/Utilities/interface/StreamID.h"

//
HGCDigiProducer::HGCDigiProducer(edm::ParameterSet const& pset,
                                 edm::ProducesCollector producesCollector,
                                 edm::ConsumesCollector& iC)
    : HGCDigiProducer(pset, iC) {
  premixStage1_ = pset.getParameter<bool>("premixStage1");
  if (premixStage1_) {
    producesCollector.produces<PHGCSimAccumulator>(theDigitizer_.digiCollection());
  } else {
    producesCollector.produces<HGCalDigiCollection>(theDigitizer_.digiCollection());
  }
  storeUnsmearedToA_ = pset.getParameter<bool>("storeUnsmearedToA");
  if (storeUnsmearedToA_) {
    if (premixStage1_)
      throw cms::Exception("Configuration") << "HGCDigiProducer: storeUnsmearedToA needs classic mixing, not premixing";
    if (theDigitizer_.toaModeByEnergy())
      throw cms::Exception("Configuration") << "HGCDigiProducer: storeUnsmearedToA needs toaMode 1 (threshold "
                                               "crossing): toaMode 0 keeps a charge-weighted time sum";
    producesCollector.produces<std::vector<std::pair<unsigned int, float>>>(theDigitizer_.digiCollection() +
                                                                            "UnsmearedToA");
  }
}

HGCDigiProducer::HGCDigiProducer(edm::ParameterSet const& pset, edm::ConsumesCollector& iC)
    : DigiAccumulatorMixMod(), theDigitizer_(pset, iC) {}

//
void HGCDigiProducer::initializeEvent(edm::Event const& event, edm::EventSetup const& es) {
  edm::Service<edm::RandomNumberGenerator> rng;
  randomEngine_ = &rng->getEngine(event.streamID());
  theDigitizer_.initializeEvent(event, es);
}

//
void HGCDigiProducer::finalizeEvent(edm::Event& event, edm::EventSetup const& es) {
  if (storeUnsmearedToA_)
    event.put(std::make_unique<std::vector<std::pair<unsigned int, float>>>(theDigitizer_.unsmearedToA()),
              theDigitizer_.digiCollection() + "UnsmearedToA");
  theDigitizer_.finalizeEvent(event, es, randomEngine_);
  randomEngine_ = nullptr;  // to precent access outside event
}

//
void HGCDigiProducer::accumulate(edm::Event const& event, edm::EventSetup const& es) {
  if (premixStage1_) {
    theDigitizer_.accumulate_forPreMix(event, es, randomEngine_);
  }

  else {
    theDigitizer_.accumulate(event, es, randomEngine_);
  }
}

void HGCDigiProducer::accumulate(PileUpEventPrincipal const& event,
                                 edm::EventSetup const& es,
                                 edm::StreamID const& streamID) {
  if (premixStage1_) {
    theDigitizer_.accumulate_forPreMix(event, es, randomEngine_);
  } else {
    theDigitizer_.accumulate(event, es, randomEngine_);
  }
}

DEFINE_DIGI_ACCUMULATOR(HGCDigiProducer);
