#pragma once
#include <map>
#include <memory>
#include <mutex>

// 前方宣言
class IDVectorConverter;

class IDVectorConverterManager {
public:
  // シングルトンインスタンスを取得
  static IDVectorConverterManager &getInstance();

  // 指定されたnに対応するIDVectorConverterを取得
  IDVectorConverter &getConverter(unsigned n);

  // コピーとムーブを禁止
  IDVectorConverterManager(const IDVectorConverterManager &) = delete;
  IDVectorConverterManager &
  operator=(const IDVectorConverterManager &) = delete;
  IDVectorConverterManager(IDVectorConverterManager &&) = delete;
  IDVectorConverterManager &operator=(IDVectorConverterManager &&) = delete;

private:
  // プライベートコンストラクタ
  IDVectorConverterManager() = default;

  // デストラクタ
  ~IDVectorConverterManager() = default;

  // 内部マップ
  std::map<unsigned, std::unique_ptr<IDVectorConverter>> converters_;

  // スレッドセーフティ用のミューテックス
  mutable std::mutex mutex_;
};
