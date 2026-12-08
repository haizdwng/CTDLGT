#include <cassert>
#include <iomanip>
#include <iostream>
#include <map>
#include <utility>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct MemoryBlock {
  int start;
  int size;
};

struct FreeNode {
  MemoryBlock block;
  FreeNode* next;
};

enum class Strategy { FirstFit, BestFit };

struct AllocationResult {
  bool success;
  int start;
  string message;
};

struct Statistics {
  int freeMemory = 0;
  int largestFreeBlock = 0;
  int freeBlockCount = 0;
  int allocatedMemory = 0;
  int allocatedBlockCount = 0;
  double externalFragmentation = 0.0;
};

class MemoryAllocator {
 public:
  MemoryAllocator(int capacity, Strategy strategy) : capacity_(capacity), strategy_(strategy), head_(nullptr) {
    reset(capacity);
  }

  ~MemoryAllocator() { clearFreeList(); }
  MemoryAllocator(const MemoryAllocator&) = delete;
  MemoryAllocator& operator=(const MemoryAllocator&) = delete;

  void reset(int capacity) {
    if (capacity <= 0) return;
    clearFreeList();
    capacity_ = capacity;
    allocated_.clear();
    head_ = new FreeNode{{0, capacity}, nullptr};
  }

  AllocationResult allocate(const string& process, int size) {
    if (process.empty() || size <= 0 || size > capacity_) {
      return {false, -1, "Ma tien trinh hoac kich thuoc cap phat khong hop le"};
    }
    if (allocated_.count(process) != 0) {
      return {false, -1, "Ma tien trinh da duoc cap phat"};
    }

    FreeNode* chosen = nullptr;
    FreeNode* chosenPrevious = nullptr;
    FreeNode* previous = nullptr;
    for (FreeNode* current = head_; current != nullptr; current = current->next) {
      if (current->block.size >= size) {
        if (strategy_ == Strategy::FirstFit) {
          chosen = current;
          chosenPrevious = previous;
          break;
        }
        if (chosen == nullptr || current->block.size < chosen->block.size) {
          chosen = current;
          chosenPrevious = previous;
        }
      }
      previous = current;
    }

    if (chosen == nullptr) {
      const Statistics current = statistics();
      const string reason = current.freeMemory >= size
        ? "Khong co khoi trong lien tuc du lon (phan manh ngoai)"
        : "Tong bo nho trong khong du";
      return {false, -1, reason};
    }

    const int start = chosen->block.start;
    allocated_[process] = {start, size};
    chosen->block.start += size;
    chosen->block.size -= size;
    if (chosen->block.size == 0) {
      if (chosenPrevious == nullptr) head_ = chosen->next;
      else chosenPrevious->next = chosen->next;
      delete chosen;
    }
    return {true, start, "Da cap phat"};
  }

  bool release(const string& process) {
    const auto found = allocated_.find(process);
    if (found == allocated_.end()) return false;
    const MemoryBlock recovered = found->second;
    allocated_.erase(found);

    FreeNode* previous = nullptr;
    FreeNode* current = head_;
    while (current != nullptr && current->block.start < recovered.start) {
      previous = current;
      current = current->next;
    }

    FreeNode* inserted = new FreeNode{recovered, current};
    if (previous == nullptr) head_ = inserted;
    else previous->next = inserted;

    if (inserted->next != nullptr && inserted->block.start + inserted->block.size == inserted->next->block.start) {
      FreeNode* following = inserted->next;
      inserted->block.size += following->block.size;
      inserted->next = following->next;
      delete following;
    }
    if (previous != nullptr && previous->block.start + previous->block.size == inserted->block.start) {
      previous->block.size += inserted->block.size;
      previous->next = inserted->next;
      delete inserted;
    }
    return true;
  }

  Statistics statistics() const {
    Statistics result;
    for (FreeNode* current = head_; current != nullptr; current = current->next) {
      result.freeMemory += current->block.size;
      if (current->block.size > result.largestFreeBlock) {
        result.largestFreeBlock = current->block.size;
      }
      ++result.freeBlockCount;
    }
    for (const auto& entry : allocated_) {
      result.allocatedMemory += entry.second.size;
      ++result.allocatedBlockCount;
    }
    if (result.freeMemory > 0) {
      result.externalFragmentation = 100.0 * (1.0 - static_cast<double>(result.largestFreeBlock) / result.freeMemory);
    }
    return result;
  }

  vector<MemoryBlock> freeBlocks() const {
    vector<MemoryBlock> result;
    for (FreeNode* current = head_; current != nullptr; current = current->next) {
      result.push_back(current->block);
    }
    return result;
  }

  bool isAllocated(const string& process) const {
    return allocated_.count(process) != 0;
  }

  int capacity() const { return capacity_; }

  bool validate() const {
    long long total = 0;
    int previousEnd = -1;
    for (FreeNode* node = head_; node != nullptr; node = node->next) {
      const long long end = static_cast<long long>(node->block.start) + node->block.size;
      if (node->block.start < 0 || node->block.size <= 0 || end > capacity_) return false;
      if (previousEnd >= node->block.start) return false;
      previousEnd = static_cast<int>(end);
      total += node->block.size;
    }

    for (auto outer = allocated_.begin(); outer != allocated_.end(); ++outer) {
      const MemoryBlock& block = outer->second;
      const long long end = static_cast<long long>(block.start) + block.size;
      if (block.start < 0 || block.size <= 0 || end > capacity_) return false;
      total += block.size;
      for (FreeNode* node = head_; node != nullptr; node = node->next) {
        const long long freeEnd = static_cast<long long>(node->block.start) + node->block.size;
        if (block.start < freeEnd && node->block.start < end) return false;
      }
      for (auto inner = next(outer); inner != allocated_.end(); ++inner) {
        const MemoryBlock& other = inner->second;
        const long long otherEnd = static_cast<long long>(other.start) + other.size;
        if (block.start < otherEnd && other.start < end) return false;
      }
    }
    return total == capacity_;
  }

  void printDetails(const string& label) const {
    const Statistics stats = statistics();
    cout << "\n" << label << ":\n";
    cout << "  Danh sach khoi trong: ";
    for (const MemoryBlock& block : freeBlocks()) {
      cout << "[" << block.start << ", " << block.start + block.size
           << ")=" << block.size << " KB ";
    }
    if (stats.freeBlockCount == 0) cout << "(rong)";
    cout << "\n  Da cap phat: ";
    if (allocated_.empty()) cout << "(rong)";
    for (const auto& entry : allocated_) {
      cout << entry.first << "@" << entry.second.start
           << ":" << entry.second.size << " KB ";
    }
    cout << "\n  Tong bo nho trong: " << stats.freeMemory
         << " KB | Khoi trong lon nhat: " << stats.largestFreeBlock
         << " KB | So khoi trong: " << stats.freeBlockCount
         << " | Phan manh ngoai: " << fixed
         << setprecision(2) << stats.externalFragmentation << "%\n";
  }

 private:
  void clearFreeList() {
    while (head_ != nullptr) {
      FreeNode* next = head_->next;
      delete head_;
      head_ = next;
    }
  }

  int capacity_;
  Strategy strategy_;
  FreeNode* head_;
  map<string, MemoryBlock> allocated_;
};

class Comparison {
 public:
  explicit Comparison(int capacity) : first_(capacity, Strategy::FirstFit), best_(capacity, Strategy::BestFit) {}

  void reset(int capacity) {
    first_.reset(capacity);
    best_.reset(capacity);
    cout << "Da khoi tao lai bo nho " << capacity << " KB cho ca hai thuat toan.\n";
  }

  void allocate(const string& process, int size) {
    printResult("First Fit", process, size, first_.allocate(process, size));
    printResult("Best Fit ", process, size, best_.allocate(process, size));
    assert(first_.validate() && best_.validate());
  }

  void release(const string& process) {
    cout << "First Fit: thu hoi " << process << " -> "
         << (first_.release(process) ? "THANH CONG" : "Khong tim thay tien trinh") << "\n";
    cout << "Best Fit : thu hoi " << process << " -> "
         << (best_.release(process) ? "THANH CONG" : "Khong tim thay tien trinh") << "\n";
    assert(first_.validate() && best_.validate());
  }

  void show() const {
    first_.printDetails("FIRST FIT");
    best_.printDetails("BEST FIT");
  }

  const MemoryAllocator& first() const { return first_; }
  const MemoryAllocator& best() const { return best_; }

 private:
  static void printResult(const string& name, const string& process, int size, const AllocationResult& result) {
    cout << name << ": cap phat " << process << " (" << size << " KB) -> ";
    if (result.success) cout << "THANH CONG tai dia chi " << result.start;
    else cout << "THAT BAI: " << result.message;
    cout << "\n";
  }

  MemoryAllocator first_;
  MemoryAllocator best_;
};

void runDemo() {
  cout << "=== TINH HUONG 1: Cung yeu cau, khac vi tri cap phat ===\n";
  Comparison simulation(500);
  for (const auto& item : vector<pair<string, int>>{{"A", 100}, {"B", 150}, {"C", 50}, {"D", 80}, {"E", 70}, {"F", 50}}) {
    simulation.allocate(item.first, item.second);
  }
  simulation.release("B");
  simulation.release("D");
  simulation.release("F");
  simulation.show();
  cout << "\nCap phat X = 70 KB:\n";
  simulation.allocate("X", 70);
  simulation.show();
  cout << "\nCap phat Y = 140 KB:\n";
  simulation.allocate("Y", 140);
  simulation.show();

  cout << "\n=== TINH HUONG 2: Gop cac khoi trong ke nhau ===\n";
  simulation.reset(200);
  simulation.allocate("P", 40);
  simulation.allocate("Q", 50);
  simulation.allocate("R", 30);
  simulation.release("Q");
  simulation.release("P");
  simulation.release("R");
  simulation.show();
}

void runTests() {
  MemoryAllocator first(500, Strategy::FirstFit);
  MemoryAllocator best(500, Strategy::BestFit);
  const vector<pair<string, int>> initial = {
      {"A", 100}, {"B", 150}, {"C", 50},
      {"D", 80}, {"E", 70}, {"F", 50}};
  for (const auto& item : initial) {
    assert(first.allocate(item.first, item.second).success);
    assert(best.allocate(item.first, item.second).success);
  }
  assert(!first.allocate("A", 1).success);
  assert(!first.allocate("INVALID", 0).success);
  for (const char* id : {"B", "D", "F"}) {
    assert(first.release(id));
    assert(best.release(id));
  }
  assert(first.allocate("X", 70).start == 100);
  assert(best.allocate("X", 70).start == 300);
  assert(first.statistics().largestFreeBlock == 80);
  assert(best.statistics().largestFreeBlock == 150);
  assert(!first.allocate("Y", 140).success);
  assert(best.allocate("Y", 140).success);
  assert(first.validate() && best.validate());

  MemoryAllocator merged(200, Strategy::BestFit);
  assert(merged.allocate("P", 40).success);
  assert(merged.allocate("Q", 50).success);
  assert(merged.allocate("R", 30).success);
  assert(merged.release("Q"));
  assert(merged.release("P"));
  assert(merged.release("R"));
  assert(!merged.release("UNKNOWN"));
  assert(merged.statistics().freeBlockCount == 1);
  assert(merged.statistics().largestFreeBlock == 200);
  assert(merged.validate());

  MemoryAllocator exact(100, Strategy::BestFit);
  assert(exact.allocate("ONE", 100).success);
  assert(exact.statistics().freeBlockCount == 0);
  assert(!exact.allocate("TWO", 1).success);
  assert(exact.release("ONE"));
  assert(exact.statistics().externalFragmentation == 0.0);
  assert(exact.validate());
  cout << "Tat ca bai kiem thu tu dong deu dat.\n";
}

void printHelp() {
  cout << "\nDanh sach lenh (don vi bo nho: KB):\n"
       << "  alloc <id> <size>  Cap phat bo nho cho tien trinh theo ca hai thuat toan\n"
       << "  free <id>          Thu hoi bo nho cua tien trinh theo ca hai thuat toan\n"
       << "  show               Hien thi khoi trong va chi so phan manh\n"
       << "  reset <capacity>   Khoi tao lai dung luong bo nho\n"
       << "  demo               Chay vi du mo phong\n"
       << "  test               Chay kiem thu tu dong\n"
       << "  help               Hien thi huong dan\n"
       << "  exit               Thoat chuong trinh\n";
}

int main(int argc, char* argv[]) {
  if (argc > 1 && string(argv[1]) == "--demo") {
    runDemo();
    return 0;
  }
  if (argc > 1 && string(argv[1]) == "--test") {
    runTests();
    return 0;
  }

  Comparison comparison(500);
  cout << "MO PHONG CAP PHAT BO NHO - FIRST FIT VA BEST FIT\n";
  printHelp();
  string line;
  while (true) {
    cout << "\n> ";
    if (!getline(cin, line)) break;
    istringstream input(line);
    string command;
    input >> command;
    if (command == "exit" || command == "quit") break;
    if (command == "help") printHelp();
    else if (command == "show") comparison.show();
    else if (command == "demo") runDemo();
    else if (command == "test") runTests();
    else if (command == "alloc") {
      string process;
      int size;
      if ((input >> process >> size) && size > 0) comparison.allocate(process, size);
      else cout << "Cach dung: alloc <id> <kich_thuoc_duong>\n";
    } else if (command == "free") {
      string process;
      if (input >> process) comparison.release(process);
      else cout << "Cach dung: free <id>\n";
    } else if (command == "reset") {
      int capacity;
      if ((input >> capacity) && capacity > 0) comparison.reset(capacity);
      else cout << "Cach dung: reset <dung_luong_duong>\n";
    } else if (!command.empty()) {
      cout << "Lenh khong hop le. Nhap help de xem huong dan.\n";
    }
  }
  return 0;
}