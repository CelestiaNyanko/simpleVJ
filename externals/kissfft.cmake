#KissFFT
string(TIMESTAMP BEFORE "%s")

CPMADDPACKAGE(
	NAME kissfft
	URL "https://github.com/mborgerding/kissfft/archive/refs/tags/131.2.0.tar.gz"
	OPTIONS("KISSFFT_STATIC ON" "KISSFFT_TEST OFF" "KISSFFT_TOOLS OFF" "KISSFFT PKGCONFIG_OFF")
)

string(TIMESTAMP AFTER "%s")
math(EXPR DELTAkissfft "${AFTER}-${BEFORE}")
MESSAGE(STATUS "kissfft TIME: ${DELTAkissfft}s")