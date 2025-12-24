telemetry packets SiliconTelescopeDeploymentPackets {

  packet CDH id 1 group 1 {
    CdhCore.cmdDisp.CommandsDispatched
    CdhCore.cmdDisp.CommandsDropped

    FileHandling.fileUplink.FilesReceived
    FileHandling.fileUplink.PacketsReceived
    FileHandling.fileDownlink.FilesSent
    FileHandling.fileDownlink.PacketsSent
    FileHandling.fileManager.CommandsExecuted

    Siliconparticletelescope.cmdSeq.CS_LoadCommands
    Siliconparticletelescope.cmdSeq.CS_CancelCommands
    Siliconparticletelescope.cmdSeq.CS_CommandsExecuted
    Siliconparticletelescope.cmdSeq.CS_SequencesCompleted
    ComCcsds.comQueue.comQueueDepth
    ComCcsds.comQueue.buffQueueDepth
    ComCcsds.commsBufferManager.TotalBuffs
    ComCcsds.commsBufferManager.CurrBuffs
    ComCcsds.commsBufferManager.HiBuffs
    #ComCcsds.tlmSend.SendLevel

    Siliconparticletelescope.rateGroup1.RgMaxTime
    Siliconparticletelescope.rateGroup2.RgMaxTime
    Siliconparticletelescope.rateGroup3.RgMaxTime
  }

  packet CDHErrors id 2 group 1 {
    CdhCore.$health.PingLateWarnings

    FileHandling.fileUplink.Warnings
    FileHandling.fileDownlink.Warnings
    FileHandling.fileManager.Errors

    Siliconparticletelescope.cmdSeq.CS_Errors
    ComCcsds.commsBufferManager.NoBuffs
    ComCcsds.commsBufferManager.EmptyBuffs

    Siliconparticletelescope.rateGroup1.RgCycleSlips
    Siliconparticletelescope.rateGroup2.RgCycleSlips
    Siliconparticletelescope.rateGroup3.RgCycleSlips
  }

  packet SystemRes1 id 5 group 2 {
    Siliconparticletelescope.systemResources.MEMORY_TOTAL
    Siliconparticletelescope.systemResources.MEMORY_USED
    Siliconparticletelescope.systemResources.NON_VOLATILE_TOTAL
    Siliconparticletelescope.systemResources.NON_VOLATILE_FREE
  }

  packet SystemRes3 id 6 group 2 {
    Siliconparticletelescope.systemResources.CPU
    Siliconparticletelescope.systemResources.CPU_00
    Siliconparticletelescope.systemResources.CPU_01
    Siliconparticletelescope.systemResources.CPU_02
    Siliconparticletelescope.systemResources.CPU_03
    Siliconparticletelescope.systemResources.CPU_04
    Siliconparticletelescope.systemResources.CPU_05
    Siliconparticletelescope.systemResources.CPU_06
    Siliconparticletelescope.systemResources.CPU_07
    Siliconparticletelescope.systemResources.CPU_08
    Siliconparticletelescope.systemResources.CPU_09
    Siliconparticletelescope.systemResources.CPU_10
    Siliconparticletelescope.systemResources.CPU_11
    Siliconparticletelescope.systemResources.CPU_12
    Siliconparticletelescope.systemResources.CPU_13
    Siliconparticletelescope.systemResources.CPU_14
    Siliconparticletelescope.systemResources.CPU_15
  }

  packet DataProducts id 21 group 3 {
    DataProducts.dpCat.CatalogDps
    DataProducts.dpCat.DpsSent

    DataProducts.dpMgr.NumSuccessfulAllocations
    DataProducts.dpMgr.NumFailedAllocations
    DataProducts.dpMgr.NumDataProducts
    DataProducts.dpMgr.NumBytes

    DataProducts.dpWriter.NumBuffersReceived
    DataProducts.dpWriter.NumBytesWritten
    DataProducts.dpWriter.NumSuccessfulWrites
    DataProducts.dpWriter.NumFailedWrites
    DataProducts.dpWriter.NumErrors

    DataProducts.dpBufferManager.TotalBuffs
    DataProducts.dpBufferManager.CurrBuffs
    DataProducts.dpBufferManager.HiBuffs
    DataProducts.dpBufferManager.NoBuffs
    DataProducts.dpBufferManager.EmptyBuffs
  }

  packet Version1 id 22 group 2 {
    CdhCore.version.FrameworkVersion
    CdhCore.version.ProjectVersion
  }

  packet Version_Library1 id 23 group 2 {
    CdhCore.version.LibraryVersion01
    CdhCore.version.LibraryVersion02
  }

  packet Version_Library2 id 24 group 2 {
    CdhCore.version.LibraryVersion03
    CdhCore.version.LibraryVersion04
  }

  packet Version_Library3 id 25 group 2 {
    CdhCore.version.LibraryVersion05
    CdhCore.version.LibraryVersion06
  }

  packet Version_Library4 id 26 group 2 {
    CdhCore.version.LibraryVersion07
    CdhCore.version.LibraryVersion08
  }

  packet Version_Library5 id 27 group 2 {
    CdhCore.version.LibraryVersion09
    CdhCore.version.LibraryVersion10
  }

  packet Version_Custom1 id 28 group 2 {
    CdhCore.version.CustomVersion01
  }

  packet Version_Custom2 id 29 group 2 {
    CdhCore.version.CustomVersion02
  }

  packet Version_Custom3 id 30 group 2 {
    CdhCore.version.CustomVersion03
  }

  packet Version_Custom4 id 31 group 2 {
    CdhCore.version.CustomVersion04
  }

  packet Version_Custom5 id 32 group 2 {
    CdhCore.version.CustomVersion05
  }

  packet Version_Custom6 id 33 group 2 {
    CdhCore.version.CustomVersion06
  }

  packet Version_Custom7 id 34 group 2 {
    CdhCore.version.CustomVersion07
  }

  packet Version_Custom8 id 35 group 2 {
    CdhCore.version.CustomVersion08
  }

  packet Version_Custom9 id 36 group 2 {
    CdhCore.version.CustomVersion09
  }

  packet Version_Custom10 id 37 group 2 {
    CdhCore.version.CustomVersion10
  }

} omit {
  CdhCore.cmdDisp.CommandErrors
}
