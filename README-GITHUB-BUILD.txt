FART PANIC — GITHUB ACTIONS BUILD

1. Create a GitHub repository named fart-panic-psp.
2. Extract this ZIP on your PC.
3. Upload the CONTENTS of this extracted folder to the repository root. The root must contain:
   .github/workflows/build.yml
   fart_panic_psp/Makefile
   fart_panic_psp/main.c
4. On GitHub, open Actions. If asked, enable workflows for the repository.
5. Select "Build Fart Panic PSP" and click "Run workflow".
   (A push to the main branch also triggers a build.)
6. Open the completed run and find Artifacts. Download "FartPanic-EBOOT" and extract it.
   It should contain EBOOT.PBP.
7. In PPSSPP, open EBOOT.PBP, or put it in PSP/GAME/FARTPANIC/EBOOT.PBP.

The workflow uses the PSPDEV pspdev/pspdev container image. A successful build confirms
compilation and artifact creation, but does not guarantee gameplay has been tested on every
PPSSPP version.
