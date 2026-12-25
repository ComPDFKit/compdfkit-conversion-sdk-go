#ifndef COMPDF_CONVERSION_SDK_COMMON_C_H
#define COMPDF_CONVERSION_SDK_COMMON_C_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <wchar.h>

#include "compdf_basictypes_c.h"

#ifdef __cplusplus
extern "C" {
#endif

/// \brief Verifies the license for using the SDK.
///
/// \param[in] license The license key string provided by the SDK.
/// \param[in] device_id Unique identifier of the device on which the SDK will be used.
/// \param[in] app_id Application ID associated with the license.
/// \return \link CSDKErrorCode \endlink indicating the success or failure of the license verification process.
COMPDFKIT_DECL
CSDKErrorCode CSDK_COMPDFKIT_CALL CPDF_LicenseVerify(const char* license, const char* device_id, const char* app_id);

/// \brief Returns the currently verified license type.
/// Returns e_CLicenseUnknown before verification, after failed verification,
/// or while releasing. Does not consume quota or verify the license again.
COMPDFKIT_DECL
CLicenseType CSDK_COMPDFKIT_CALL CPDF_GetLicenseType(void);

/// \brief Initializes the SDK with the specified resource path.
///
/// Same as CPDF_InitializeEx(resource_path, false). Microsoft Office font
/// directories (Word's application bundle and the Office cloud-font cache) are
/// skipped by default so macOS 15+ does not prompt for cross-app data access.
/// Call CPDF_InitializeEx(resource_path, true) if you need Office fonts scanned.
///
/// \param[in] resource_path Path to the resources required by the SDK.
COMPDFKIT_DECL
void CSDK_COMPDFKIT_CALL CPDF_Initialize(COMPDFKIT_STRING resource_path);

/// \brief Initializes the SDK with the specified resource path and Office font scan option.
///
/// \param[in] resource_path Path to the resources required by the SDK.
/// \param[in] scan_office_fonts True to also scan Microsoft Office font directories
///            (Word's application bundle and the Office cloud-font cache); false to
///            skip them and avoid cross-app container access prompts on macOS 15+.
COMPDFKIT_DECL
void CSDK_COMPDFKIT_CALL CPDF_InitializeEx(COMPDFKIT_STRING resource_path, bool scan_office_fonts);

/// \brief Initializes the SDK with optional process-wide runtime configuration.
///
/// When config is NULL, keeps the current/default (all-Auto) configuration.
/// When config is non-NULL, validates and applies it atomically BEFORE running
/// SDK initialization (fail-fast with zero partial side effects on invalid args
/// or busy state). Safe to call either before or after CPDF_LicenseVerify();
/// note that changing non-default opencv_num_threads requires calling this
/// (or CPDF_SetRuntimeConfig) before CPDF_LicenseVerify().
///
/// \return e_CErrSuccess on success; e_CErrInvalidArg if config is invalid;
///         e_CErrConverting if active work/models are running, release is
///         pending, or OpenCV threads were already latched with a different value.
COMPDFKIT_DECL
CSDKErrorCode CSDK_COMPDFKIT_CALL CPDF_InitializeWithConfig(
    COMPDFKIT_STRING resource_path,
    bool scan_office_fonts,
    const CRuntimeConfig* config);

/// \brief Configures logging settings for the SDK.
///
/// When both flags are false, only error messages are logged.
/// \param[in] enable_info If true, enables info level logging (info, warning and error messages).
/// \param[in] enable_warning If true and enable_info is false, enables warning level logging (warning and error messages).
COMPDFKIT_DECL
void CSDK_COMPDFKIT_CALL CPDF_SetLogger(bool enable_info, bool enable_warning);

/// \brief Sets the minimum log severity level.
///
/// \param[in] level Severity level (see \link CLogLevel \endlink: 0=debug, 1=info, 2=warning, 3=error, 4=off).
COMPDFKIT_DECL
void CSDK_COMPDFKIT_CALL CPDF_SetLogLevel(int level);

/// \brief Registers or clears a custom callback sink for SDK log messages.
///
/// When a non-null callback is registered, log messages are delivered to the callback
/// instead of standard output. Pass NULL to unregister the callback.
/// \param[in] callback Callback receiving (level, message, user_data), or NULL to clear.
/// \param[in] user_data Opaque user pointer forwarded to the callback on each invocation.
COMPDFKIT_DECL
void CSDK_COMPDFKIT_CALL CPDF_SetLogCallback(CLogCallback callback, void* user_data);

/// \brief Merges DocumentAI components from a model package used for advanced processing like OCR.
/// \pre Stop new SDK calls and join all active conversion/inference callers
/// before configuring or reloading models; lifecycle calls must be serialized.
///
/// Each call loads only the capabilities contained in the given model package and
/// merges them with the capabilities already loaded; it does not replace them.
/// If a package fails to load, the capabilities loaded before are kept.
///
/// \param[in] model_path Path to the model package file, e.g. "documentai.model".
/// \param[in] gpu_id Index of the GPU used by the AI model. -1 disables GPU.
/// \return \link CSDKErrorCode \endlink indicating the success or failure of loading the model package.
/// e_CErrInvalidArg if model_path is empty; e_CErrConverting while conversion tasks
/// are running or a release is pending.
COMPDFKIT_DECL
CSDKErrorCode CSDK_COMPDFKIT_CALL CPDF_SetDocumentAIModel(
    COMPDFKIT_STRING model_path, int gpu_id);

/// \brief Retrieves the number of pages in a given PDF file.
///
/// \param[in] file_path Path to the PDF file.
/// \param[in] password Password for opening the PDF file (if required).
/// \return The number of pages in the PDF file; 0 if the file cannot be opened
/// (for example, a wrong password); -1 while library resources are being released or configured.
COMPDFKIT_DECL
int CSDK_COMPDFKIT_CALL CPDF_GetPageCount(COMPDFKIT_STRING file_path, COMPDFKIT_STRING password);

/// \brief Returns the remaining page quota.
/// \return >= 0: actual remaining pages, -1: not initialized,
///         -2: unlimited, -3: quota file corrupted.
COMPDFKIT_DECL
int CSDK_COMPDFKIT_CALL CPDF_GetRemainingPageQuota(void);

/// \brief Retrieves the version of the SDK.
///
/// \param[out] version Caller-allocated buffer that receives the null-terminated
/// version string, e.g. "4.4.0". It must be large enough for the string, e.g. 32 bytes.
COMPDFKIT_DECL
void CSDK_COMPDFKIT_CALL CPDF_GetVersion(char* version);

/// \brief Safely retrieves the null-terminated SDK version string with explicit buffer bounds.
///
/// When buffer is NULL and required_size is non-NULL, writes the required byte count
/// (including the trailing NUL terminator) and returns e_CErrSuccess without writing to buffer.
/// When buffer_size is smaller than required, sets *required_size (if non-NULL), leaves
/// buffer empty (if buffer_size > 0) without overflowing, and returns e_CErrOutOfMemory.
/// \param[out] buffer Caller-allocated buffer, or NULL to query required_size.
/// \param[in] buffer_size Capacity of buffer in bytes.
/// \param[out] required_size Optional output receiving the required byte count including NUL.
/// \return e_CErrSuccess, e_CErrOutOfMemory, or e_CErrInvalidArg.
COMPDFKIT_DECL
CSDKErrorCode CSDK_COMPDFKIT_CALL CPDF_GetVersionEx(char* buffer, size_t buffer_size, size_t* required_size);

/// \brief Releases all resources and cleans up the SDK.
/// If synchronous conversion tasks are still running, cleanup is deferred until
/// the last one returns; new tasks are refused meanwhile.
/// \pre Stop new SDK calls and join all active callers before releasing resources.
COMPDFKIT_DECL
void CSDK_COMPDFKIT_CALL CPDF_Release(void);

/// \brief Release the memory by the AI model. If you want to use the AI function again after this call, you need to call the \link CPDF_SetDocumentAIModel \endlink interface again.
/// \pre Stop new SDK calls and join all conversion/inference callers first.
/// This function does not cancel in-flight or queued inference.
COMPDFKIT_DECL
void CSDK_COMPDFKIT_CALL CPDF_ReleaseDocumentAIModel(void);

/// \brief Sets the number of AI models for layout analysis and table recognition.
/// \pre Call before inference starts, or after stopping and joining all callers.
/// The call is ignored while conversion tasks are running or a release is pending.
///
/// \param[in] layout_model_count Number of layout analysis models to be used.
/// \param[in] table_model_count Number of table recognition models to be used.
COMPDFKIT_DECL
void CSDK_COMPDFKIT_CALL CPDF_SetDocumentAIModelCount(int layout_model_count, int table_model_count);

/// \brief Zero-initializes a CRuntimeConfig struct and sets struct_size.
/// \return e_CErrSuccess on success, e_CErrInvalidArg if config is NULL or struct_size is invalid.
COMPDFKIT_DECL
CSDKErrorCode CSDK_COMPDFKIT_CALL CPDF_RuntimeConfigInit(CRuntimeConfig* config, uint32_t struct_size);

/// \brief Zero-initializes a CEffectiveRuntimeConfig struct and sets struct_size.
/// \return e_CErrSuccess on success, e_CErrInvalidArg if effective is NULL or struct_size is invalid.
COMPDFKIT_DECL
CSDKErrorCode CSDK_COMPDFKIT_CALL CPDF_EffectiveRuntimeConfigInit(CEffectiveRuntimeConfig* effective, uint32_t struct_size);

/// \brief Sets process-wide runtime configuration (Pre-Init / Quiescent-Only).
/// Valid before CPDF_Initialize() and after CPDF_Release().
/// \return e_CErrSuccess on success, e_CErrInvalidArg on invalid arguments, e_CErrConverting when busy/active.
COMPDFKIT_DECL
CSDKErrorCode CSDK_COMPDFKIT_CALL CPDF_SetRuntimeConfig(const CRuntimeConfig* config);

/// \brief Retrieves the currently stored desired runtime configuration.
/// Caller must initialize out_config->struct_size (e.g. via CPDF_RuntimeConfigInit).
/// \return e_CErrSuccess on success, e_CErrInvalidArg on invalid arguments.
COMPDFKIT_DECL
CSDKErrorCode CSDK_COMPDFKIT_CALL CPDF_GetRuntimeConfig(CRuntimeConfig* out_config);

/// \brief Retrieves a read-only diagnostic snapshot of effective runtime configuration across Conversion/Sluice and DocumentAI domains.
/// Caller must initialize out_effective->struct_size (e.g. via CPDF_EffectiveRuntimeConfigInit).
/// \return e_CErrSuccess on success, e_CErrInvalidArg on invalid arguments.
COMPDFKIT_DECL
CSDKErrorCode CSDK_COMPDFKIT_CALL CPDF_GetEffectiveRuntimeConfig(CEffectiveRuntimeConfig* out_effective);

#ifdef __cplusplus
}
#endif

#endif /* COMPDF_CONVERSION_SDK_COMMON_C_H */
