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

#include <chrono>
#include <condition_variable>
#include <mutex>

class TimedCountDownLatch {
public:
	explicit TimedCountDownLatch(int count)
	: _count(count) {
	}

	TimedCountDownLatch(const TimedCountDownLatch &) = delete;
	TimedCountDownLatch &operator=(const TimedCountDownLatch &) = delete;

	void countDown() {
		std::unique_lock lock(_mutex);
		if (_count > 0) {
			_count--;
		}
		if (_count == 0) {
			_cv.notify_all();
		}
	}

	bool await(std::chrono::milliseconds timeout) {
		std::unique_lock lock(_mutex);
		if (_count == 0) {
			return true;
		}
		return _cv.wait_for(lock, timeout, [this] { return _count == 0; });
	}

private:
	std::mutex _mutex;
	std::condition_variable _cv;
	int _count = 0;

};

TextWithTags extractText(not_null<HistoryItem*> item);
bool mediaDownloadable(const Data::Media *media);
