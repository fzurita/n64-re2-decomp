/* Merged Pure-C TU: ovl01/musyx/synthdata (profile=gcc281_o2_nofix4300_asn64) */
#include "musyx_types.h"
#include "types.h"
#include "re2_constants.h"

extern s32 msx_dataKeymapNum;
extern DATA_TAB synth_keymap_data_table[1024];
extern DATA_TAB dataKeymapTab[256];
extern LAYER_TAB dataLayerTab[256];
extern s32 dataLayerNum;
extern DATA_TAB dataCurveTab[2048];
extern s32 dataCurveNum;
extern SDIR_TAB dataSmpSDirs[128];
extern s32 dataSmpSDirNum;
extern MAC_MAINTAB dataMacMainTab[512];
extern MAC_SUBTAB dataMacSubTabmem[2048];
extern s32 dataMacTotal;
extern s32 msx_st_dataGetMacro_base;
extern s32 msx_st_dataGetMacro_main;
extern MAC_SUBTAB msx_st_dataGetMacro_key;
extern u32 msx_st_dataGetMacro_result;
extern SDIR_DATA msx_st_dataGetSample_key;
extern u32 msx_st_dataGetSample_result;
extern F5Ptr32 msx_st_dataGetSample_sheader;
extern FX_GROUP dataFXGroups[128];
extern s32 dataFXGroupNum;
extern DATA_TAB msx_st_dataGetCurve_key;
extern u32 msx_st_dataGetCurve_result;
extern DATA_TAB msx_st_dataGetKeymap_key;
extern u32 msx_st_dataGetKeymap_result;
extern LAYER_TAB msx_st_dataGetLayer_key;
extern u32 msx_st_dataGetLayer_result;
extern FX_TAB msx_st_dataGetFX_key;

extern void hwDisableIrq(void);
extern void hwEnableIrq(void);
extern void hwPrepareSample(void **sdir_info, void **smp_data);
extern void hwRemoveSample(void *, void *);
extern void hwInitSampleMem(void);

extern s32 maccmp(void *first_cmp_rec_ptr, void *second_cmp_rec_ptr);
extern s32 smpcmp(u16 *first_cmp_entry_ptr, u16 *second_cmp_entry_ptr);
extern s32 curvecmp(void *first_cmp_rec_ptr, void *second_cmp_rec_ptr);
extern s32 layercmp(void *first_cmp_rec_ptr, void *second_cmp_rec_ptr);
extern int fxcmp(u16 *first_cmp_entry_ptr, u16 *second_cmp_entry_ptr);
extern void *sndBSearch(void *key, void *base, s32 num, s32 len, SND_COMPARE cmp);

bool dataInsertKeymap(u16 cid, void *keymapdata) {
    long i;
    long j;
    hwDisableIrq();

    for (i = 0; i < msx_dataKeymapNum && synth_keymap_data_table[i].id < cid; ++i)
        ;

    if (i < msx_dataKeymapNum) {
        if (synth_keymap_data_table[i].id != cid) {
            if (msx_dataKeymapNum < 2048) {
                for (j = msx_dataKeymapNum - 1; j >= i; --j) {
                    synth_keymap_data_table[j + 1] = synth_keymap_data_table[j];
                }
                ++msx_dataKeymapNum;
            } else {
                hwEnableIrq();
                return 0;
            }
        } else {
            synth_keymap_data_table[i].refCount++;
            hwEnableIrq();
            return 0;
        }
    } else if (msx_dataKeymapNum < 2048) {
        ++msx_dataKeymapNum;
    } else {
        hwEnableIrq();
        return 0;
    }

    synth_keymap_data_table[i].id = cid;
    synth_keymap_data_table[i].data = (u32)keymapdata;
    synth_keymap_data_table[i].refCount = 1;
    hwEnableIrq();
    return 1;
}

bool dataRemoveKeymap(u16 sid) {
  long i;
  long j;
  hwDisableIrq();
  for (i = 0; i < msx_dataKeymapNum && dataKeymapTab[i].id != sid; ++i)
    ;
  if (i != msx_dataKeymapNum && --dataKeymapTab[i].refCount == 0) {
    for (j = i + 1; j < msx_dataKeymapNum; j++) {
      dataKeymapTab[j - 1] = dataKeymapTab[j];
    }
    --msx_dataKeymapNum;
    hwEnableIrq();
    return 1;
  }
  hwEnableIrq();
  return 0;
}

bool dataInsertLayer(u16 cid, void *layerdata, u16 size) {
  long i;
  long j;
  hwDisableIrq();
  for (i = 0; i < dataLayerNum && dataLayerTab[i].id < cid; ++i)
    ;
  if (i < dataLayerNum) {
    if (dataLayerTab[i].id != cid) {
      if (dataLayerNum < 256) {
        for (j = dataLayerNum - 1; j >= i; --j)
          dataLayerTab[j + 1] = dataLayerTab[j];
        ++dataLayerNum;
      } else {
        hwEnableIrq();
        return 0;
      }
    } else {
      dataLayerTab[i].refCount++;
      hwEnableIrq();
      return 0;
    }
  } else if (dataLayerNum < 256) {
    ++dataLayerNum;
  } else {
    hwEnableIrq();
    return 0;
  }
  dataLayerTab[i].id = cid;
  dataLayerTab[i].data = (u32)layerdata;
  dataLayerTab[i].num = size;
  dataLayerTab[i].refCount = 1;
  hwEnableIrq();
  return 1;
}

bool dataRemoveLayer(u16 sid) {
  long i;
  long j;
  hwDisableIrq();
  for (i = 0; i < dataLayerNum && dataLayerTab[i].id != sid; ++i)
    ;
  if (i != dataLayerNum && --dataLayerTab[i].refCount == 0) {
    for (j = i + 1; j < dataLayerNum; j++) {
      dataLayerTab[j - 1] = dataLayerTab[j];
    }
    --dataLayerNum;
    hwEnableIrq();
    return 1;
  }
  hwEnableIrq();
  return 0;
}

bool dataInsertCurve(u16 cid, void *curvedata) {
  long i;
  long j;
  hwDisableIrq();
  for (i = 0; i < dataCurveNum && dataCurveTab[i].id < cid; ++i)
    ;
  if (i < dataCurveNum) {
    if (dataCurveTab[i].id != cid) {
      if (dataCurveNum < 2048) {
        for (j = dataCurveNum - 1; j >= i; --j)
          dataCurveTab[j + 1] = dataCurveTab[j];
        ++dataCurveNum;
      } else {
        hwEnableIrq();
        return 0;
      }
    } else {
      hwEnableIrq();
      dataCurveTab[i].refCount++;
      return 0;
    }
  } else if (dataCurveNum < 2048) {
    ++dataCurveNum;
  } else {
    hwEnableIrq();
    return 0;
  }
  dataCurveTab[i].id = cid;
  dataCurveTab[i].data = (u32)curvedata;
  dataCurveTab[i].refCount = 1;
  hwEnableIrq();
  return 1;
}

bool dataRemoveCurve(u16 sid) {
  long i;
  long j;
  hwDisableIrq();
  for (i = 0; i < dataCurveNum && dataCurveTab[i].id != sid; ++i)
    ;
  if (i != dataCurveNum && --dataCurveTab[i].refCount == 0) {
    for (j = i + 1; j < dataCurveNum; j++) {
      dataCurveTab[j - 1] = dataCurveTab[j];
    }
    --dataCurveNum;
    hwEnableIrq();
    return 1;
  }
  hwEnableIrq();
  return 0;
}

bool dataInsertSDir(SDIR_DATA *sdir, void *smp_data) {
  s32 i;
  SDIR_DATA *s;
  u16 n;
  u16 j;
  for (i = 0; i < dataSmpSDirNum && dataSmpSDirs[i].data != (u32)sdir; ++i)
    ;
  if (i == dataSmpSDirNum) {
    if (dataSmpSDirNum < 8) {
      for (n = 0, s = sdir; s->id != INVALID_IDX_U16; ++n, s++)
        ;
      hwDisableIrq();
      dataSmpSDirs[dataSmpSDirNum].data = (u32)sdir;
      dataSmpSDirs[dataSmpSDirNum].numSmp = n;
      dataSmpSDirs[dataSmpSDirNum].base = (u32)smp_data;
      for (j = 0, s = sdir; j < n; ++j, ++s) {
        s->ref_cnt = 0;
      }
      ++dataSmpSDirNum;
      hwEnableIrq();
      return 1;
    } else {
      return 0;
    }
  }
  return 1;
}

static __inline__ bool _dataRemoveSDirTable(struct SDIR_DATA *sdir) {
  long j;
  long index;
  for (index = 0; index < dataSmpSDirNum && dataSmpSDirs[index].data != (u32)sdir; ++index) {
  }
  if (index != dataSmpSDirNum) {
    hwDisableIrq();
    for (j = index + 1; j < dataSmpSDirNum; ++j) {
      dataSmpSDirs[j - 1] = dataSmpSDirs[j];
    }
    --dataSmpSDirNum;
    hwEnableIrq();
    return 1;
  }
  return 0;
}

bool dataRemoveSDir(u16 sid) {
  u32 i;
  u8 found;
  u8 any_ref;
  SDIR_DATA *sdir;
  found = 0;
  for (i = 0; i < dataSmpSDirNum; ++i) {
    any_ref = 0;
    for (sdir = F5_PTR(SDIR_DATA, dataSmpSDirs[i].data); sdir->id != INVALID_IDX_U16; ++sdir) {
      if (sdir->id == sid) {
        if (--sdir->ref_cnt == 0) {
          hwRemoveSample(&sdir->header, F5_PTR(void, sdir->offset));
        }
        found = 1;
      }
      if (sdir->ref_cnt != 0) {
        any_ref = 1;
      }
    }
    if (found) {
      if (!any_ref) {
        _dataRemoveSDirTable(F5_PTR(SDIR_DATA, dataSmpSDirs[i].data));
      }
      return 1;
    }
  }
  return 0;
}

bool dataInsertMacro(u16 mid, void *macroaddr) {
  long main;
  long pos;
  long base;
  long i;
  hwDisableIrq();
  main = mid >> 6;
  if (dataMacMainTab[main].num == 0) {
    pos = base = dataMacMainTab[main].subTabIndex = dataMacTotal;
  } else {
    base = dataMacMainTab[main].subTabIndex;
    for (i = 0; i < dataMacMainTab[main].num && dataMacSubTabmem[base + i].id < mid; ++i) {
    }
    if (i < dataMacMainTab[main].num) {
      pos = base + i;
      if (dataMacSubTabmem[pos].id == mid) {
        dataMacSubTabmem[pos].refCount++;
        hwEnableIrq();
        return 0;
      }
    } else {
      pos = base + i;
    }
  }
  if (dataMacTotal < 2048) {
    for (i = 0; i < 512; ++i) {
      if (dataMacMainTab[i].subTabIndex > base) {
        dataMacMainTab[i].subTabIndex++;
      }
    }
    i = dataMacTotal - 1;
    for (; i >= pos; --i) {
      dataMacSubTabmem[i + 1] = dataMacSubTabmem[i];
    }
    dataMacSubTabmem[pos].id = mid;
    dataMacSubTabmem[pos].data = (u32)(macroaddr);
    dataMacSubTabmem[pos].refCount = 1;
    dataMacMainTab[main].num++;
    dataMacTotal++;
    hwEnableIrq();
    return 1;
  }
  hwEnableIrq();
  return 0;
}

bool dataRemoveMacro(u16 mid) {
  s32 main;
  s32 base;
  s32 i;
  hwDisableIrq();
  main = mid >> 6;
  if (dataMacMainTab[main].num != 0) {
    base = dataMacMainTab[main].subTabIndex;
    for (i = 0; i < dataMacMainTab[main].num && dataMacSubTabmem[base + i].id != mid; ++i) {
    }
    if (i < dataMacMainTab[main].num) {
      if (--dataMacSubTabmem[base + i].refCount == 0) {
        for (i = base + i + 1; i < dataMacTotal; ++i) {
          dataMacSubTabmem[i - 1] = dataMacSubTabmem[i];
        }
        for (i = 0; i < 512; ++i) {
          if (dataMacMainTab[i].subTabIndex > base) {
            --dataMacMainTab[i].subTabIndex;
          }
        }
        --dataMacMainTab[main].num;
        --dataMacTotal;
      }
    }
  }
  hwEnableIrq();
  return 0;
}

MSTEP *dataGetMacro(u16 mid) {
  msx_st_dataGetMacro_main = mid >> 6;
  if (dataMacMainTab[msx_st_dataGetMacro_main].num != 0) {
    msx_st_dataGetMacro_base = dataMacMainTab[msx_st_dataGetMacro_main].subTabIndex;
    msx_st_dataGetMacro_key.id = mid;
    if ((msx_st_dataGetMacro_result = (u32)(MAC_SUBTAB *)sndBSearch(&msx_st_dataGetMacro_key, &dataMacSubTabmem[msx_st_dataGetMacro_base], dataMacMainTab[msx_st_dataGetMacro_main].num,
                                           sizeof(MAC_SUBTAB), maccmp)) != 0) {
      return (MSTEP *)F5_PTR(void, F5_PTR(MAC_SUBTAB, msx_st_dataGetMacro_result)->data);
    }
  }
  return NULL;
}

s32 dataGetSample(u16 sid, SAMPLE_INFO *newsmp) {
  long i;
  msx_st_dataGetSample_key.id = sid;
  for (i = 0; i < dataSmpSDirNum; ++i) {
    if ((msx_st_dataGetSample_result = (u32)(SDIR_DATA *)sndBSearch(&msx_st_dataGetSample_key, F5_PTR(SDIR_DATA, dataSmpSDirs[i].data), dataSmpSDirs[i].numSmp,
                                          sizeof(SDIR_DATA), smpcmp)) != 0) {
      newsmp->info = ((SDIR_DATA *)msx_st_dataGetSample_result)->header.info;
      *(F5Ptr32B *)&newsmp->addr = (*(F5Ptr32B *)&((SDIR_DATA *)msx_st_dataGetSample_result)->addr);
      newsmp->offset = 0;
      msx_st_dataGetSample_sheader = (F5Ptr32)(u32)&((SDIR_DATA *)msx_st_dataGetSample_result)->header;
      newsmp->loop = ((SAMPLE_HEADER *)msx_st_dataGetSample_sheader)->loopOffset;
      newsmp->length = ((SAMPLE_HEADER *)msx_st_dataGetSample_sheader)->length & 0xffffff;
      newsmp->loopLength = ((SAMPLE_HEADER *)msx_st_dataGetSample_sheader)->loopLength;
      newsmp->compType = ((SAMPLE_HEADER *)msx_st_dataGetSample_sheader)->length >> 24;
      return 0;
    }
  }
  return -1;
}

bool dataInsertFX(u16 gid, struct FX_TAB *fx, u16 fxNum) {
  long i;
  for (i = 0; i < dataFXGroupNum && dataFXGroups[i].gid != gid; ++i) {
  }
  if (i == dataFXGroupNum) {
    if (dataFXGroupNum < 128) {
      hwDisableIrq();
      dataFXGroups[dataFXGroupNum].gid = gid;
      dataFXGroups[dataFXGroupNum].fxNum = fxNum;
      dataFXGroups[dataFXGroupNum].fxTab = (u32)fx;
      for (i = 0; i < fxNum; ++i, fx++) {
        fx->vGroup = 31;
      }
      dataFXGroupNum++;
      hwEnableIrq();
      return 1;
    }
  }
  return 0;
}

bool dataRemoveFX(u16 gid) {
  long i;
  long j;
  for (i = 0; i < dataFXGroupNum && dataFXGroups[i].gid != gid; ++i) {
  }
  if (i != dataFXGroupNum) {
      hwDisableIrq();
      for (j = i + 1; j < dataFXGroupNum; j++) {
        dataFXGroups[j - 1] = dataFXGroups[j];
      }
      --dataFXGroupNum;
      hwEnableIrq();
    return 1;
  }
  return 0;
}

bool dataAddSampleReference(u16 sid, SDIR_DATA *sdir) {
  u32 i;
  void *sheader;
  for (i = 0; i < dataSmpSDirNum; ++i) {
    if (F5_PTR(SDIR_DATA, dataSmpSDirs[i].data) == sdir) {
      break;
    }
  }
  while (sdir->id != INVALID_IDX_U16) {
    if (sdir->id == sid) {
      if (sdir->ref_cnt == 0) {
        sdir->addr = (u32)((size_t)sdir->offset + (size_t)F5_PTR(void, dataSmpSDirs[i].base));
        sheader = &sdir->header;
        hwPrepareSample(&sheader, (void **)&sdir->addr);
      }
      ++sdir->ref_cnt;
      break;
    }
    ++sdir;
  }
  return 1;
}

bool dataRemoveSDirTable(struct SDIR_DATA *sdir) {
  long j;
  long index;
  for (index = 0; index < dataSmpSDirNum && dataSmpSDirs[index].data != (u32)sdir; ++index) {
  }
  if (index != dataSmpSDirNum) {
    hwDisableIrq();
    for (j = index + 1; j < dataSmpSDirNum; ++j) {
      dataSmpSDirs[j - 1] = dataSmpSDirs[j];
    }
    --dataSmpSDirNum;
    hwEnableIrq();
    return 1;
  }
  return 0;
}

void *dataGetCurve(u16 cid) {
  msx_st_dataGetCurve_key.id = cid;
  if ((msx_st_dataGetCurve_result =
           (u32)(DATA_TAB *)sndBSearch(&msx_st_dataGetCurve_key, dataCurveTab, dataCurveNum, sizeof(DATA_TAB), curvecmp))) {
    return F5_PTR(void, F5_PTR(DATA_TAB, msx_st_dataGetCurve_result)->data);
  }
  return NULL;
}

void *dataGetKeymap(u16 cid) {
  msx_st_dataGetKeymap_key.id = cid;
  if ((msx_st_dataGetKeymap_result =
           (u32)(DATA_TAB *)sndBSearch(&msx_st_dataGetKeymap_key, dataKeymapTab, msx_dataKeymapNum, sizeof(DATA_TAB), curvecmp))) {
    return F5_PTR(void, F5_PTR(DATA_TAB, msx_st_dataGetKeymap_result)->data);
  }
  return NULL;
}

void *dataGetLayer(u16 cid, u16 *n) {
  msx_st_dataGetLayer_key.id = cid;
  if ((msx_st_dataGetLayer_result = (u32)(LAYER_TAB *)sndBSearch(&msx_st_dataGetLayer_key, dataLayerTab, dataLayerNum, sizeof(LAYER_TAB),
                                        layercmp))) {
    *n = F5_PTR(LAYER_TAB, msx_st_dataGetLayer_result)->num;
    return F5_PTR(void, F5_PTR(LAYER_TAB, msx_st_dataGetLayer_result)->data);
  }
  return NULL;
}

FX_TAB *dataGetFX(u16 fid) {
  FX_TAB *ret;
  long i;
  msx_st_dataGetFX_key.id = fid;
  for (i = 0; i < dataFXGroupNum; ++i) {
    if ((ret = (FX_TAB *)sndBSearch(&msx_st_dataGetFX_key, F5_PTR(FX_TAB, dataFXGroups[i].fxTab), dataFXGroups[i].fxNum,
                                    sizeof(FX_TAB), fxcmp))) {
      return ret;
    }
  }
  return NULL;
}

void dataInit(void) {
    long i;
    dataSmpSDirNum = 0;
    dataCurveNum = 0;
    msx_dataKeymapNum = 0;
    dataLayerNum = 0;
    dataFXGroupNum = 0;
    dataMacTotal = 0;
    for (i = 0; i < 512; ++i) {
        dataMacMainTab[i].num = 0;
        dataMacMainTab[i].subTabIndex = 0;
    }
    hwInitSampleMem();
}

s32 maccmp(void *a, void *b) {
    return ((MAC_SUBTAB *)a)->id - ((MAC_SUBTAB *)b)->id;
}

s32 smpcmp(u16 *a, u16 *b) {
    return *a - *b;
}

s32 curvecmp(void *a, void *b) {
    return ((DATA_TAB *)a)->id - ((DATA_TAB *)b)->id;
}

s32 layercmp(void *a, void *b) {
    return ((LAYER_TAB *)a)->id - ((LAYER_TAB *)b)->id;
}

s32 fxcmp(u16 *a, u16 *b) {
    return *a - *b;
}
