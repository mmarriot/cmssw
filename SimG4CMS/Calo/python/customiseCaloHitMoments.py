import FWCore.ParameterSet.Config as cms

HGCAL_COLLECTIONS = ["HGCHitsEE", "HGCHitsHEfront", "HGCHitsHEback"]


def customiseCaloHitMoments(process, collections=HGCAL_COLLECTIONS):
    """Store <collection>Moments next to the PCaloHits; keep them with 'keep *_g4SimHits_*Moments_*'."""
    process.g4SimHits.Watchers.append(
        cms.PSet(type=cms.string("CaloHitMomentsProducer"),
                 CaloHitMomentsProducer=cms.PSet(collections=cms.vstring(*collections))))
    return process
