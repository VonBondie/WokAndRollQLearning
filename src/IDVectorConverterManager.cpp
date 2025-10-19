#include "IDVectorConverterManager.h"
#include "IDVectorConverter.h"
#include <stdexcept>

IDVectorConverterManager &IDVectorConverterManager::getInstance() {
  static IDVectorConverterManager instance;
  return instance;
}

IDVectorConverter &IDVectorConverterManager::getConverter(unsigned n) {
  std::lock_guard<std::mutex> lock(mutex_);

  // 既存のコンバーターを検索
  auto it = converters_.find(n);
  if (it != converters_.end()) {
  return *(it->second);
  }

  // 新しいコンバーターを作成
  auto converter = std::make_unique<IDVectorConverter>(n);
  IDVectorConverter &ref = *converter;
  converters_[n] = std::move(converter);

  return ref;
}
