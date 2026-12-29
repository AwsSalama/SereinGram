/*
 * This is the source code of AyuGram for Desktop.
 *
 * We do not and cannot prevent the use of our code,
 * but be respectful and credit the original author.
 *
 * Copyright @Radolyn, 2026
 */
#pragma once

#include "data/data_media_types.h"
#include "history/history_item.h"
#include "ui/text/text_entity.h"

TextWithTags extractText(not_null<HistoryItem*> item);
bool mediaDownloadable(const Data::Media *media);
