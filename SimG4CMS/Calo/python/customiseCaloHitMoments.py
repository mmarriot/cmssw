import FWCore.ParameterSet.Config as cms

# The HGCAL PCaloHit collections, whose sensitive detectors are CaloSDs fed by ProcessHits alone.
HGCAL_COLLECTIONS = ["HGCHitsEE", "HGCHitsHEfront", "HGCHitsHEback"]


def customiseCaloHitMoments(process, collections=HGCAL_COLLECTIONS):
    """g4SimHits also puts <collection>Moments (std::vector<PCaloHitMoments>, parallel to the PCaloHits) for the given
    collections. An output keeps them with `keep *_g4SimHits_*Moments_*`."""
    process.g4SimHits.Watchers.append(
        cms.PSet(type=cms.string("CaloHitMomentsProducer"),
                 CaloHitMomentsProducer=cms.PSet(collections=cms.vstring(*collections))))
    return process
