# EMVbase (PBOC/EMV) Example Library 🛠️

**Overview**

This repository contains headers and example code focused on EMV/PBOC payment processing logic. It includes an example program, `main.cpp`, which demonstrates a typical flow: selecting PPSE, parsing PSE/FCI, selecting an application, executing a transaction, and retrieving the EMV 55 field.

**Supported Cards**

- This project targets cards that are compliant with the EMV standard.
- American Express (AMEX) cards that implement the EMV standard are also supported. Note that some card brands or issuers may use different AIDs or have subtle, issuer-specific behavior—ensure your application selects the correct AID and handles card-brand-specific requirements when needed.

---

## Structure 📁

- `main.cpp` — **Example program** (select PPSE, parse PSE, select an AID, perform transaction, and display the 55 field / AID 5A if present).
- `emv_visa.h` — Visa-specific interface (inherits from `EMVbase`).
- `emvBase.h` — Core EMV/PBOC base class and tag/structure definitions.
- `DataType.h` — Project-specific type definitions and aliases.
- `openssl/` — Local OpenSSL header collection (headers only).
- `RSAEuro/` — RSA/hash-related headers.
- `src/` — Additional headers/implementations (inspect as needed).

> Note: The repository currently primarily contains header files and `main.cpp`. To build and run the example you usually need matching source (.cpp) implementations or a prebuilt library.

---

## Example (`main.cpp`) 📌

The example in `main.cpp` shows a common usage pattern:

1. Perform a hardware/RF initialization check.
2. Initialize EMV environment via `visa.Pro_QpbocInt()`.
3. Send a SELECT PPSE APDU and parse the PSE (`PSEParse` + `AppSelect`).
4. Execute the transaction flow (GPO + read records) using `QpbocTradeProc`.
5. Run offline authentication and read the 55 field with `TQpboc_LosCard()` and `Get55Info()`.
6. If FCI contains tag 5A (PAN), print it.

This example is intended to illustrate API usage and call order; it is not a complete end-to-end deployment and depends on underlying implementations.

---

## Build & Run 🔧

If the project lacks corresponding implementation (.cpp) files or a library, compiling `main.cpp` will usually fail at link-time with undefined references. Common approaches:

- Quick compile (works only if implementations are provided or inlined):

```bash
# from the project root (code/)
clang++ -std=c++17 -I. main.cpp -o emv_demo
# or with g++
# g++ -std=c++17 -I. main.cpp -o emv_demo
```

- If implementations are missing, either add the source files (e.g., `emvBase.cpp`, `emv_visa.cpp`) and compile together:

```bash
clang++ -std=c++17 -I. main.cpp emvBase.cpp emv_visa.cpp -o emv_demo
```

- Or link against a prebuilt library:

```bash
# assuming libemv.a exists
clang++ -std=c++17 -I. main.cpp -L./lib -lemv -o emv_demo
```

- On macOS, to use system OpenSSL (if required):

```bash
brew install openssl
clang++ -std=c++17 -I/usr/local/opt/openssl/include -L/usr/local/opt/openssl/lib main.cpp -lcrypto -o emv_demo
```

---

## Dependencies & Notes ⚠️

- The repository contains OpenSSL header files locally but not necessarily a full OpenSSL implementation — install and link the appropriate OpenSSL on your system when needed.
- Core EMV/PBOC logic may be missing implementations; you will need to add source files or a prebuilt library to run the example.
- The example may depend on hardware (RF reader) or platform-specific drivers; verify interfaces and drivers before running on actual hardware.

