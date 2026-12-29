/*
 * This is the source code of AyuGram for Desktop.
 *
 * We do not and cannot prevent the use of our code,
 * but be respectful and credit the original author.
 *
 * Copyright @Radolyn, 2026
 */
#include "serein/messages/forward/forward_helpers.h"

#include "data/data_poll.h"
#include "ui/text/text_entity.h"

TextWithTags extractText(not_null<HistoryItem*> item) {
	auto result = TextWithTags();

	auto text = QString();
	if (const auto media = item->media()) {
		if (const auto poll = media->poll()) {
			text.append("\xF0\x9F\x93\x8A ") // 📊
				.append(poll->question.text).append("\n");
			for (const auto &answer : poll->answers) {
				text.append("• ").append(answer.text.text).append("\n");
			}
		}
	}

	result.tags = TextUtilities::ConvertEntitiesToTextTags(
		item->originalText().entities);
	result.text = text.isEmpty() ? item->originalText().text : text;
	return result;
}

bool mediaDownloadable(const Data::Media *media) {
	return media
		&& !media->webpage()
		&& !media->poll()
		&& !media->game()
		&& !media->invoice()
		&& !media->location()
		&& !media->paper()
		&& !media->giveawayStart()
		&& !media->giveawayResults()
		&& !media->sharedContact()
		&& !media->call();
}
