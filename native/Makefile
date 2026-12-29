# make            نسخة الحاسوب للفحص   |  make asan   مع الفحص الدقيق للذاكرة
# make android    مكتبتا arm64 و arm   (ANDROID_NDK)
SRC := $(wildcard src/*.cpp src/*/*.cpp src/systems/*/*.cpp)
HB  := third_party/harfbuzz/harfbuzz.cc
CPP := $(filter-out src/main_%.cpp src/systems/%, $(SRC)) $(wildcard src/systems/*/*.cpp)
T   ?= desk
ifeq ($(T),desk)
CXX := clang++
F   := -O2 -g1 -DDESK
MAIN := src/main_desktop.cpp
OUT := build/demo
L   := -lEGL -lGLESv2
else ifeq ($(T),asan)
CXX := clang++
F   := -O1 -g -DDESK -fsanitize=address,undefined -fno-sanitize=float-divide-by-zero
MAIN := src/main_desktop.cpp
OUT := build/demo_asan
L   := -fsanitize=address,undefined -lEGL -lGLESv2
else
NB  := $(ANDROID_NDK)/toolchains/llvm/prebuilt/linux-x86_64/bin
G   := $(ANDROID_NDK)/sources/android/native_app_glue
CXX := $(NB)/$(if $(filter arm64-v8a,$(T)),aarch64-linux-android24,armv7a-linux-androideabi24)-clang++
F   := -O2 -fPIC -fvisibility=hidden -I$(G)
MAIN := src/main_android.cpp
OUT := build/apk/lib/$(T)/libsafara.so
L   := build/o/$(T)/glue.o -shared -static-libstdc++ -u ANativeActivity_onCreate -Wl,--gc-sections -Wl,-z,max-page-size=16384 -Wl,--no-undefined -Wl,-s -landroid -llog -lEGL -lGLESv3
endif
O   := build/o/$(T)
F   += -std=c++20 -w -ffp-contract=off -ffunction-sections -fdata-sections
OBJ := $(patsubst %,$(O)/%.o,$(CPP) $(MAIN))
all: $(OUT)
$(O)/%.cpp.o: %.cpp
	@mkdir -p $(@D); $(CXX) $(F) -MMD -c $< -o $@
$(O)/hb.o: $(HB)
	@mkdir -p $(@D); $(CXX) $(filter-out -fsanitize% -fno-sanitize% -g%,$(F)) -O2 -DHB_LEAN -DHB_NO_MT -fno-exceptions -fno-rtti -Ithird_party/harfbuzz -c $< -o $@
$(O)/glue.o: $(G)/android_native_app_glue.c
	@mkdir -p $(@D); $(CXX) -x c -O2 -fPIC -I$(G) -c $< -o $@
$(OUT): $(OBJ) $(O)/hb.o $(if $(G),$(O)/glue.o)
	@mkdir -p $(@D); $(CXX) $(OBJ) $(O)/hb.o $(L) -o $@ && echo $@
asan:
	@$(MAKE) --no-print-directory T=asan
android:
	@$(MAKE) --no-print-directory T=arm64-v8a && $(MAKE) --no-print-directory T=armeabi-v7a
-include $(OBJ:.o=.d)
.PHONY: all asan android
