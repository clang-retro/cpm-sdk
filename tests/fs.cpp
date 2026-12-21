#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <string>
#include <system_error>
#include <vector>

/* <filesystem> on CP/M: a drive is the only directory. Files have a size
 * in 128-byte records, and the read-only attribute is the only
 * permission. Prints ALL PASSED. */
namespace fs = std::filesystem;
static int fails;
#define CHECK(c) do { if (!(c)) { std::printf("FAIL %d: %s\n", __LINE__, #c); fails++; } } while (0)

/* Write n bytes to a new binary file. */
static void make(const char *name, unsigned n) {
  FILE *f = std::fopen(name, "wb");
  for (unsigned i = 0; i < n; i++) std::fputc('a' + i % 26, f);
  std::fclose(f);
}

int main() {
  fs::path p = "B:FILE.TXT";
  CHECK(p.root_name() == "B:" && p.filename() == "FILE.TXT");
  CHECK(p.stem() == "FILE" && p.extension() == ".TXT");

  std::error_code ec;
  fs::remove("FST1.DAT", ec);
  fs::remove("FST2.DAT", ec);
  make("FST1.DAT", 300);
  CHECK(fs::exists("FST1.DAT") && fs::is_regular_file("FST1.DAT"));
  CHECK(fs::file_size("FST1.DAT") == 384); // three records
  CHECK(!fs::exists("NONE.DAT"));
  (void)fs::file_size("NONE.DAT", ec);
  CHECK(ec == std::errc::no_such_file_or_directory);
  CHECK(fs::is_directory(".") && fs::is_directory("A:"));

  std::vector<std::string> names;
  for (auto &e : fs::directory_iterator("."))
    if (e.path().filename().string().rfind("FST", 0) == 0)
      names.push_back(e.path().filename().string());
  CHECK(names.size() == 1 && names[0] == "FST1.DAT");

  fs::copy_file("FST1.DAT", "FST2.DAT");
  CHECK(fs::file_size("FST2.DAT") == 384);
  fs::resize_file("FST2.DAT", 130);
  CHECK(fs::file_size("FST2.DAT") == 256);
  fs::resize_file("FST2.DAT", 1000);
  CHECK(fs::file_size("FST2.DAT") == 1024);
  fs::resize_file("FST2.DAT", 0);
  CHECK(fs::file_size("FST2.DAT") == 0);
  fs::rename("FST2.DAT", "FST3.DAT");
  CHECK(!fs::exists("FST2.DAT") && fs::exists("FST3.DAT"));

#ifndef NO_ATTR
  fs::permissions("FST1.DAT", fs::perms::owner_write | fs::perms::group_write | fs::perms::others_write,
                  fs::perm_options::remove);
  CHECK((fs::status("FST1.DAT").permissions() & fs::perms::owner_write) == fs::perms::none);
  fs::permissions("FST1.DAT", fs::perms::owner_write, fs::perm_options::add);
  CHECK((fs::status("FST1.DAT").permissions() & fs::perms::owner_write) != fs::perms::none);
#endif

  fs::path cwd = fs::current_path();
  CHECK(cwd.has_root_name());
  CHECK(fs::canonical("fst1.dat") == cwd.string() + "FST1.DAT");
  auto sp = fs::space(".");
  CHECK(sp.capacity > 0 && sp.available <= sp.capacity);

  CHECK(fs::remove("FST1.DAT") && !fs::exists("FST1.DAT"));
  CHECK(fs::remove("FST3.DAT"));
  std::puts(fails ? "FAILED" : "ALL PASSED");
  return fails;
}
