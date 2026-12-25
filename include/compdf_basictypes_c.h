#ifndef COMPDF_CONVERSION_SDK_BASICTYPES_C_H
#define COMPDF_CONVERSION_SDK_BASICTYPES_C_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <wchar.h>

#if defined(__has_include)
#if __has_include("com_config_macros.h")
#include "com_config_macros.h"
#else
#include "com_config_macros.h"
#endif
#else
#include "com_config_macros.h"
#endif

#ifdef __cplusplus
extern "C" {
#endif

#if defined(_WIN32)
#define COMPDFKIT_STRING const wchar_t*
#define CSDK_COMPDFKIT_CALL __stdcall
#else
#define COMPDFKIT_STRING const char*
#define CSDK_COMPDFKIT_CALL
#endif  // _WIN32

/// \brief Type of the currently verified license.
typedef enum _CLicenseType {
    e_CLicenseUnknown = 0,
    e_CLicenseTrial = 1,
    e_CLicenseFormal = 2
} CLicenseType;

/// \brief Log severity level.
typedef enum _CLogLevel {
    /// Debug level (most verbose).
    e_CLogDebug = 0,
    /// Informational messages and above.
    e_CLogInfo = 1,
    /// Warning and error messages (default).
    e_CLogWarning = 2,
    /// Error messages only.
    e_CLogError = 3,
    /// Logging completely disabled (silent).
    e_CLogOff = 4
} CLogLevel;

/// \brief Error code.
typedef enum _CSDKErrorCode {
    /// Success, and no error occurs.
    e_CErrSuccess = 0,
    /// Conversion process was canceled.
    e_CErrCancel = 1,
    /// File cannot be found or could not be opened.
    e_CErrFile = 2,
    /// Invalid password. Usually, this error may occur when loading a PDF document with password. When meet this, user should load document again with correct password.
    e_CErrPDFPassword = 3,
    /// PDF page failed to load.
    e_CErrPDFPage = 4,
    /// Format is invalid. For files, this may also mean that file is corrupted.
    e_CErrPDFFormat = 5,
    /// PDF document is encrypted by some unsupported security handler.
    e_CErrPDFSecurity = 6,
    /// Out-of-memory error occurs.
    e_CErrOutOfMemory = 7,
    /// System I/O error.
    e_CErrIO = 8,
    /// Folder compression failed.
    e_CErrCompress = 9,

    /// The license is invalid
    e_CErrLicenseInvalid = 20,
    /// The license has expired
    e_CErrLicenseExpire = 21,
    /// The license does not support the current platform
    e_CErrLicenseUnsupportedPlatform = 22,
    /// The license does not support the application id
    e_CErrLicenseUnsupportedID = 23,
    /// The license does not support the device id
    e_CErrLicenseUnsupportedDevice = 24,
    /// The license does not have the function permission
    e_CErrLicensePermissionDeny = 25,
    /// License has not been initialized
    e_CErrLicenseUninitialized = 26,
    /// Illegal access to the API interface
    e_CErrLicenseIllegalAccess = 27,
    /// Failed to read license file
    e_CErrLicenseFileReadFailed = 28,
    /// The license does not have OCR permissions.
    e_CErrLicenseOCRPermissionDeny = 29,
    /// The current conversion concurrency exceeds the license limit.
    e_CErrLicenseConcurrencyExceeded = 30,
    /// The current conversion pages exceed the license limit.
    e_CErrLicensePageLimitExceeded = 31,
    /// The quota persistence file has been tampered with.
    e_CErrLicenseQuotaCorrupted = 32,

    /// No tables found in the source file.
    e_CErrNoTable = 40,
    /// Failed to call OCR recognition
    e_CErrOCRFailure = 41,

    /// Currently executing conversion task.
    e_CErrConverting = 60,

    /// Invalid argument provided.
    e_CErrInvalidArg = 80,
    /// The handle is invalid, possibly uninitialized or already released.
    e_CErrInvalidHandle = 81,
    /// The model file format is invalid or corrupted.
    e_CErrModelInvalidFormat = 82,
    /// The model does not support the requested function or operation.
    e_CErrModelFunctionUnsupported = 83,
    /// The model format is not supported by this system or SDK.
    e_CErrModelFormatUnsupported = 84,
    /// The model is incompatible with the current SDK version.
    e_CErrModelSDKMismatch = 85,
    /// The image data is empty or not provided.
    e_CErrImageDataEmpty = 86,
    /// The image width or height is invalid (e.g., less than or equal to zero).
    e_CErrImageWHError = 87,
    /// The image format is not supported.
    e_CErrImageUnsupportedFormat = 88,
    /// The image is invalid or corrupted.
    e_CErrImageInvalid = 89,
    /// The resource (e.g., license, token) has expired.
    e_CErrExpire = 90,
    /// A required argument is missing.
    e_CErrMissingArg = 91,
    /// The current license does not support calling this API.
    e_CErrLicenseUnsupportedAPI = 92,
    /// The license does not match the device, module, or version.
    e_CErrLicenseMismatch = 93,
    /// The table data is invalid or null.
    e_CErrInvalidTable = 94,

    /// The source document uses a feature this SDK cannot fully reproduce,
    /// or the requested output cannot carry the input's content. A usable
    /// output may still have been written: Word to PDF normally still
    /// produces the PDF and reports this in its optional diagnostics.
    /// Distinct from e_CErrIO: nothing failed on the disk or in the writer.
    e_CErrUnsupportedFeature = 95,

    /// Unknown error
    e_CErrUnknown = 100
}CSDKErrorCode;

/// \brief OCR language.
typedef enum _COCRLanguage{
    /// Unknown language.
    e_CUNKNOWN = 0,
    /// Chinese (Simplified).
    e_CCHINESE,
    /// Chinese (Traditional).
    e_CCHINESE_TRA,
    /// English.
    e_CENGLISH,
    /// Korean.
    e_CKOREAN,
    /// Japanese.
    e_CJAPANESE,
    /// Latin.
    e_CLATIN,
    /// Devanagari.
    e_CDEVANAGARI,
    /// Cyrillic.
    e_CCYRILLIC,
    /// Arabic.
    e_CARABIC,
    /// Tamil.
    e_CTAMIL,
    /// Telugu.
    e_CTELUGU,
    /// Kannada.
    e_CKANNADA,
    /// THAI.
    e_CTHAI,
    /// GREEK.
    e_CGREEK,
    /// Eslav.
    e_CEslav,
    /// Automatically select language.
    e_CAUTO
} COCRLanguage;

/// \brief Page layout mode.
typedef enum _CPageLayoutMode{
    /// Box mode.
    e_PageLayoutModeBox,
    /// Flowing mode.
    e_PageLayoutModeFlow
} CPageLayoutMode;

/// \brief OCR option.
typedef enum _COCROption
{
    /// Recognize illegal characters in PDF documents.
    e_CInvalidCharacter,
    /// Recognize scanned pages in PDF documents.
    e_CScanPage,
    /// Recognize illegal characters and scanned pages in PDF documents.
    e_CInvalidCharacterAndScanPage,
    /// Recognize all characters on all pages.
    e_CAll,
} COCROption;

/// \brief DocumentAI table recognition model profile.
typedef enum _CTableRecognitionAccuracy
{
    /// Prioritize recognition accuracy; may use more resources.
    e_CHighAccuracy = 0,
    /// Balanced recognition accuracy, resource usage, and throughput.
    e_CBalanced = 1,
} CTableRecognitionAccuracy;

/// \brief Image color mode.
typedef enum _CImageColorMode
{
    /// Color mode.
    e_CColor,
    /// Gray mode.
    e_CGray,
    /// Binary mode.
    e_CBinary,
} CImageColorMode;

/// \brief Image type.
typedef enum _CImageType
{
    /// .jpg.
    e_CJPG,
    /// .jpeg.
    e_CJPEG,
    /// .jp2.
    e_CJPEG2000,
    /// .png.
    e_CPNG,
    /// .bmp.
    e_CBMP,
    /// .tiff.
    e_CTIFF,
    /// .tga.
    e_CTGA,
    /// .gif.
    e_CGIF,
    /// .webp
    e_CWEBP,
} CImageType;

/// \brief Excel Worksheet option.
typedef enum _CExcelWorksheetOption
{
    /// A worksheet to contain only one table.
    e_CForTable,
    /// A worksheet to contain table for PDF Page.
    e_CForPage,
    /// A worksheet to contain table for PDF Document.
    e_CForDocument
} CExcelWorksheetOption;

/// \brief Html option.
typedef enum _CHtmlOption
{
    /// Convert the entire PDF file into a single HTML file.
    e_CSinglePage,
    /// Convert the PDF file into a single HTML file with an outline for navigation at the beginning of the HTML page.
    e_CSinglePageWithBookmark,
    /// Convert the PDF file into multiple HTML files.
    e_CMultiPage,
    /// Convert the PDF file into multiple HTML files. Each HTML file corresponds to a PDF page, and users can navigate to the next HTML file via a link at the bottom of the HTML page.
    e_CMultiPageWithBookmark,
} CHtmlOption;

/// \brief How the PDF bookmarks (the outline shown in a reader's navigation
/// panel) are generated when converting a Word document to PDF.
typedef enum _CWordPdfBookmarkMode {
    /// Do not generate bookmarks.
    e_CWordPdfBookmarkNone = 0,
    /// One bookmark per heading, that is per paragraph with an outline level,
    /// nested by level.
    e_CWordPdfBookmarkHeadings,
    /// One bookmark per Word bookmark, named after it.
    e_CWordPdfBookmarkWordBookmarks,
} CWordPdfBookmarkMode;

/// \brief Policy controlling OpenType OS/2 fsType font embedding enforcement.
typedef enum _CFontEmbeddingPolicy {
    /// Strictly enforce OpenType OS/2 fsType permissions (default).
    e_CFontEmbedStrictCompliance = 0,
    /// Allow host-installed 0x0002 fonts when caller holds embedding rights;
    /// 0x0100 and 0x0200 remain enforced.
    e_CFontEmbedHostLicensedPermissive = 1,
} CFontEmbeddingPolicy;

/// \brief Which worksheets are exported when converting an Excel workbook to PDF.
typedef enum _CExcelPdfPublishScope {
    /// Export all visible worksheets in the workbook.
    e_CExcelPdfPublishEntireWorkbook = 0,
    /// Export only the workbook's active worksheet.
    e_CExcelPdfPublishActiveSheet = 1,
    /// Export only the worksheets listed in excel_pdf_sheet_names.
    e_CExcelPdfPublishSpecificSheets = 2,
} CExcelPdfPublishScope;

/// \brief How PDF bookmarks are generated when converting an Excel workbook to PDF.
typedef enum _CExcelPdfBookmarkMode {
    /// Do not generate bookmarks.
    e_CExcelPdfBookmarkNone = 0,
    /// One top-level bookmark per exported worksheet.
    e_CExcelPdfBookmarkSheets = 1,
} CExcelPdfBookmarkMode;

/// \brief Page scaling override when converting an Excel workbook to PDF.
typedef enum _CExcelPdfFitMode {
    e_CExcelPdfFitFollowFile = 0,
    e_CExcelPdfFitNoScaling = 1,
    e_CExcelPdfFitSheetOnOnePage = 2,
    e_CExcelPdfFitAllColumnsOnOnePage = 3,
    e_CExcelPdfFitAllRowsOnOnePage = 4,
} CExcelPdfFitMode;

/// \brief Paper size override when converting an Excel workbook to PDF.
/// Values match ECMA-376 ST_PaperSize (except e_CExcelPdfPaperSizeFollowFile = 0).
typedef enum _CExcelPdfPaperSize {
    e_CExcelPdfPaperSizeFollowFile = 0,
    e_CExcelPdfPaperSizeLetter = 1,
    e_CExcelPdfPaperSizeTabloid = 3,
    e_CExcelPdfPaperSizeLegal = 5,
    e_CExcelPdfPaperSizeExecutive = 7,
    e_CExcelPdfPaperSizeA3 = 8,
    e_CExcelPdfPaperSizeA4 = 9,
    e_CExcelPdfPaperSizeA5 = 11,
    e_CExcelPdfPaperSizeB4 = 12,
    e_CExcelPdfPaperSizeB5 = 13,
} CExcelPdfPaperSize;

/// \brief Page orientation override when converting an Excel workbook to PDF.
typedef enum _CExcelPdfOrientation {
    e_CExcelPdfOrientationFollowFile = 0,
    e_CExcelPdfOrientationPortrait = 1,
    e_CExcelPdfOrientationLandscape = 2,
} CExcelPdfOrientation;

/// \brief Tri-state override for Excel page-setup boolean print options.
typedef enum _CExcelPdfPrintOption {
    e_CExcelPdfPrintFollowFile = 0,
    e_CExcelPdfPrintOn = 1,
    e_CExcelPdfPrintOff = 2,
} CExcelPdfPrintOption;

/// \brief How cell comments are printed when converting an Excel workbook to PDF.
typedef enum _CExcelPdfCommentMode {
    e_CExcelPdfCommentFollowFile = 0,
    e_CExcelPdfCommentNone = 1,
    e_CExcelPdfCommentAtEnd = 2,
    e_CExcelPdfCommentAsDisplayed = 3,
} CExcelPdfCommentMode;

/// \brief Convert options.
typedef struct _CConvertOption{
    /// Whether to enable AI layout analysis during conversion.
    bool enable_ai_layout;

    /// Whether to enable AI table recognition during conversion.
    bool enable_ai_table_recognition;

    /// Whether to contain images when converting,which takes effect only when enable_ocr is false.
    bool contain_image;

    /// Whether to contain page background images when converting,which takes effect only when enable_ocr is true.
    bool contain_page_background_image;

    /// Whether to contain table when convert pdf to json.
    bool json_contain_table;

    /// Whether to contain annotations when converting.
    bool contain_annotation;

    /// Whether to set contain all pdf content to the xlsx file.
    bool excel_all_content;

    /// Whether to set to save the table in csv format.
    bool excel_csv_format;

    /// Whether to use OCR.
    bool enable_ocr;

    /// Whether to make the text transparent in the output document.
    bool transparent_text;

    /// Whether format table when convert pdf to txt.
    bool txt_table_format;

    /// Whether to enhance the image path.
    bool image_path_enhance;

    /// Whether to convert formulas to images.
    bool formula_to_image;

    /// Whether to automatically create folder when exporting multiple documents.
    bool auto_create_folder;

    /// whether to output one document per page.
    bool output_document_per_page;

    /// Number of OCR languages specified in the languages array.
    int language_count;

    /// Specify the image scaling of the image file.
    float image_scaling;

    /// Specify the layout mode.
    CPageLayoutMode page_layout_mode;

    /// Specify the Excel worksheet option.
    CExcelWorksheetOption excel_worksheet_option;

    /// Specify the Html option.
    CHtmlOption html_option;

    /// Specify the OCR option.
    COCROption ocr_option;

    /// Specify the image color mode of the image file.
    CImageColorMode image_color_mode;

    /// Specify the image type of the image file.
    CImageType image_type;

    /// Specify the fontname to convert, e.g. "Arial".
    char font_name[256];

    /// Specify the pages to convert, e.g. "1-3,5,7-9". Empty converts every page.
    /// For PowerPoint to PDF it selects 1-based original slide numbers (hidden slides keep their
    /// numbers and are skipped unless ppt_pdf_include_hidden_slides is true); out-of-range slide
    /// numbers are skipped and only valid slides are exported (returns e_CErrPDFPage if none remain).
    char page_ranges[256];

    /// Specify the OCR languages: an array of language_count entries, at most 32 of
    /// which are used. If OCR is enabled and no language is given, English is used.
    COCRLanguage* languages;

    /// Whether to classify and correct document orientation before OCR image recognition.
    /// Takes effect only when enable_ocr is true; requires the document_process.model package.
    bool enable_document_orientation_classification;

    /// Whether to apply DocumentAI dewarp before OCR image recognition.
    /// Takes effect only when enable_ocr is true; requires the document_process.model package.
    bool enable_document_dewarp;

    /// Whether to size the output page from the image's own resolution, matching it
    /// to the nearest standard paper. Only takes effect when the input is an image
    /// file; when disabled, one image pixel becomes one page point.
    bool enable_auto_page_size;

    /// Specify the output page width in points (1 pt = 1/72 inch), or 0 to not
    /// specify one. Set together with custom_page_height to choose the page
    /// outright, which takes precedence over enable_auto_page_size. The size is
    /// used exactly as given, orientation included, and the image is scaled to
    /// fit inside it without cropping. Only takes effect when the input is an
    /// image file. For example A4 is 595.28 x 841.89, JIS B5 is 515.91 x 728.50.
    float custom_page_width;

    /// Specify the output page height in points. See custom_page_width.
    float custom_page_height;

    /// Table recognition accuracy. CPDF_CONVERT_OPTION_DEFAULT sets e_CBalanced;
    /// a zero-initialized structure gives e_CHighAccuracy. e_CHighAccuracy requires
    /// the table_legacy.model package; if the model of the requested accuracy is not
    /// loaded, the conversion still succeeds, but tables are recognized
    /// with the rule-based method instead, so the result differs.
    CTableRecognitionAccuracy table_recognition_accuracy;

    /// How the PDF bookmarks are generated. Only takes effect for Word to PDF.
    CWordPdfBookmarkMode word_pdf_bookmark_mode;

    /// Policy controlling OpenType OS/2 fsType font embedding enforcement.
    CFontEmbeddingPolicy font_embedding_policy;

    /// Which worksheets to export for Excel to PDF.
    CExcelPdfPublishScope excel_pdf_publish_scope;

    /// Number of entries in excel_pdf_sheet_names.
    int excel_pdf_sheet_name_count;

    /// UTF-8 worksheet names to export when excel_pdf_publish_scope is e_CExcelPdfPublishSpecificSheets.
    const char* const* excel_pdf_sheet_names;

    /// Whether to ignore manual Print_Area definitions when converting Excel to PDF.
    bool excel_pdf_ignore_print_areas;

    /// Whether to write workbook core properties into PDF metadata.
    bool excel_pdf_include_document_properties;

    /// How PDF bookmarks are generated for Excel to PDF.
    CExcelPdfBookmarkMode excel_pdf_bookmark_mode;

    /// Page scaling override for Excel to PDF.
    CExcelPdfFitMode excel_pdf_fit_mode;

    /// Paper size override for Excel to PDF.
    CExcelPdfPaperSize excel_pdf_paper_size;

    /// Page orientation override for Excel to PDF.
    CExcelPdfOrientation excel_pdf_orientation;

    /// Whether to print gridlines override for Excel to PDF.
    CExcelPdfPrintOption excel_pdf_print_gridlines;

    /// Whether to print row and column headings override for Excel to PDF.
    CExcelPdfPrintOption excel_pdf_print_headings;

    /// How cell comments are printed override for Excel to PDF.
    CExcelPdfCommentMode excel_pdf_comment_mode;

    /// Whether to include hidden slides when converting PowerPoint to PDF.
    /// Defaults to false (matches PowerPoint's default PDF export).
    bool ppt_pdf_include_hidden_slides;
} CConvertOption;

#define CPDF_CONVERT_OPTION_DEFAULT { \
    true, true, true, true, true, true, false, false, false, true, true, false, true, true, false, \
    0, 4.0f, e_PageLayoutModeFlow, e_CForTable, e_CSinglePage, e_CAll, e_CColor, e_CJPG, \
    {0}, {0}, 0, false, false, false, 0.0f, 0.0f, e_CBalanced, e_CWordPdfBookmarkNone, \
    e_CFontEmbedStrictCompliance, \
    e_CExcelPdfPublishEntireWorkbook, 0, 0, false, true, e_CExcelPdfBookmarkNone, \
    e_CExcelPdfFitFollowFile, e_CExcelPdfPaperSizeFollowFile, e_CExcelPdfOrientationFollowFile, \
    e_CExcelPdfPrintFollowFile, e_CExcelPdfPrintFollowFile, e_CExcelPdfCommentFollowFile, \
    false \
}

typedef enum compdf_runtime_switch {
    e_CRuntimeAuto     = 0,
    e_CRuntimeEnabled  = 1,
    e_CRuntimeDisabled = 2
} CRuntimeSwitch;

typedef enum compdf_ort_threads_mode {
    e_COrtThreadsAuto       = 0,
    e_COrtThreadsExplicit   = 1,
    e_COrtThreadsOrtDefault = 2
} COrtThreadsMode;

typedef enum compdf_ort_arena_mode {
    e_COrtArenaAuto      = 0,
    e_COrtArenaDefault   = 1,
    e_COrtArenaNoPattern = 2,
    e_COrtArenaKSame     = 3,
    e_COrtArenaNoArena   = 4
} COrtArenaMode;

typedef enum compdf_ort_arena_shrink_mode {
    e_COrtShrinkAuto = 0,
    e_COrtShrinkOff  = 1,
    e_COrtShrinkDet  = 2,
    e_COrtShrinkAll  = 3
} COrtArenaShrinkMode;

typedef enum compdf_runtime_domain_state {
    e_CRuntimeDomainUninit   = 0,
    e_CRuntimeDomainActive   = 1,
    e_CRuntimeDomainDegraded = 2
} CRuntimeDomainState;

typedef enum compdf_runtime_field_bit {
    e_CRuntimeFieldOrtIntraThreads     = 1u << 0,
    e_CRuntimeFieldOpenCvThreads       = 1u << 1,
    e_CRuntimeFieldOrtAllowSpinning    = 1u << 2,
    e_CRuntimeFieldOrtSharedSession    = 1u << 3,
    e_CRuntimeFieldOrtGlobalThreadpool = 1u << 4,
    e_CRuntimeFieldOrtArenaMode        = 1u << 5,
    e_CRuntimeFieldOrtArenaShrink      = 1u << 6,
    e_CRuntimeFieldSluice              = 1u << 7,
    e_CRuntimeFieldModelCounts         = 1u << 8,
    e_CRuntimeFieldHardwareProbe       = 1u << 9
} CRuntimeFieldBit;

typedef enum compdf_runtime_status_flag {
    e_CRuntimeStatusSluiceBuilt              = 1u << 0,
    e_CRuntimeStatusSluiceRunning            = 1u << 1,
    e_CRuntimeStatusSluiceDegraded           = 1u << 2,
    e_CRuntimeStatusDocAiBuilt               = 1u << 3,
    e_CRuntimeStatusDocAiBridgeDegraded      = 1u << 4,
    e_CRuntimeStatusOrtBackendAvailable      = 1u << 5,
    e_CRuntimeStatusOrtEnvActive             = 1u << 6,
    e_CRuntimeStatusOpenCvInitialized        = 1u << 7,
    e_CRuntimeStatusOpenCvHostPreserved      = 1u << 8,
    e_CRuntimeStatusMixedOrtSessions         = 1u << 9,
    e_CRuntimeStatusShrinkGuardedOrtLt119    = 1u << 10,
    e_CRuntimeStatusShrinkGuardedNoArena     = 1u << 11,
    e_CRuntimeStatusProfilingBypassesCache   = 1u << 12,
    e_CRuntimeStatusNonCpuProvider           = 1u << 13,
    e_CRuntimeStatusOrtThreadsOrtDefault     = 1u << 14,
    e_CRuntimeStatusLowMemSluiceSuppressed   = 1u << 15,
    e_CRuntimeStatusLowMemBudgetScaled       = 1u << 16,
    e_CRuntimeStatusRamAvailEstimatedFromTot = 1u << 17,
    e_CRuntimeStatusRamHeadroomUnknown       = 1u << 18,
    e_CRuntimeStatusCpuProbeEstimated        = 1u << 19,
    e_CRuntimeStatusLibraryDrainFailed       = 1u << 20,
    e_CRuntimeStatusOpenCvSequentialZero     = 1u << 21
} CRuntimeStatusFlag;

/* Fixed cross-library env_override_mask bits (0..8 from DocumentAI, 9, 11..13 from Conversion SDK) */
typedef enum compdf_env_override_bit {
    e_CEnvOvrDaIntraThreads      = 1u << 0,
    e_CEnvOvrDaOpenCvThreads     = 1u << 1,
    e_CEnvOvrDaAllowSpinning     = 1u << 2,
    e_CEnvOvrDaSharedSession     = 1u << 3,
    e_CEnvOvrDaGlobalThreadpool  = 1u << 4,
    e_CEnvOvrDaArenaMode         = 1u << 5,
    e_CEnvOvrDaArenaShrink       = 1u << 6,
    e_CEnvOvrDaDiagnostics       = 1u << 7,
    e_CEnvOvrDaProfilePrefix     = 1u << 8,
    e_CEnvOvrSluiceEnable        = 1u << 9,
    /* bit 10 reserved (formerly e_CEnvOvrSluiceLib, removed with static Sluice) */
    e_CEnvOvrSluiceWorkers       = 1u << 11,
    e_CEnvOvrSluiceBudgetMb      = 1u << 12,
    e_CEnvOvrOpenCvThreads       = 1u << 13
} CEnvOverrideBit;

/* 96 bytes, align=4, 0 padding. */
typedef struct compdf_runtime_config {
    uint32_t struct_size;               /* Exact: sizeof(CRuntimeConfig) = 96 */
    uint32_t sluice_enabled;            /* CRuntimeSwitch */
    uint32_t sluice_workers;            /* 0=Auto; [1..64] */
    uint32_t memory_budget_mb;          /* 0=Auto; [64..524288] MiB (512 GiB) */
    uint32_t layout_model_count;        /* 0=Auto; [1..32] */
    uint32_t table_model_count;         /* 0=Auto; [1..32] */
    uint32_t ocr_model_count;           /* 0=Auto; [1..32] */
    uint32_t ort_intra_op_threads_mode; /* COrtThreadsMode */
    int32_t  ort_intra_op_threads;      /* 0 when Auto/OrtDefault; [1..1024] when Explicit/shorthand */
    int32_t  opencv_num_threads;        /* 0=Auto(1); -1=Preserve host; [1..1024]=Explicit */
    uint32_t ort_allow_spinning;        /* CRuntimeSwitch */
    uint32_t ort_shared_session;        /* CRuntimeSwitch */
    uint32_t ort_global_threadpool;     /* CRuntimeSwitch */
    uint32_t ort_arena_mode;            /* COrtArenaMode */
    uint32_t ort_arena_shrink;          /* COrtArenaShrinkMode */
    uint32_t reserved[9];               /* Permanently zero */
} CRuntimeConfig;

/* 144 bytes, align=4, 0 padding. Read-only independent-domain diagnostic snapshot. */
typedef struct compdf_effective_runtime_config {
    uint32_t struct_size;                /* Exact: sizeof(CEffectiveRuntimeConfig) = 144 */
    uint32_t valid_fields_mask;          /* CRuntimeFieldBit */
    uint32_t sluice_state;               /* CRuntimeDomainState: 0=UNINIT, 1=ACTIVE, 2=DEGRADED */
    uint32_t da_state;                   /* CRuntimeDomainState: 0=UNINIT, 1=ACTIVE, 2=DEGRADED */
    uint32_t status_flags;               /* CRuntimeStatusFlag */
    uint32_t config_revision;            /* Conversion domain revision */
    uint32_t da_config_revision;         /* DocumentAI domain revision (0 if unavailable) */
    uint32_t sluice_generation;          /* 0=Stopped/unstarted; >=1=Running Sluice gen */
    uint32_t ort_env_generation;         /* 0=no live OrtEnvState; >=1=active Env gen */
    uint32_t sluice_active;              /* 1 iff sluice_state == ACTIVE, else 0 */
    uint32_t sluice_workers;             /* Active if Running, planned if Stopped & enabled, else 0 */
    uint32_t memory_budget_mb;           /* Active if Running, planned if Stopped & enabled, else 0 */
    uint32_t layout_model_count;         /* Resolved target capacity [1..32] */
    uint32_t table_model_count;          /* Resolved target capacity [1..32] */
    uint32_t ocr_model_count;            /* Resolved target capacity [1..32] */
    uint32_t live_layout_models;         /* Instantiated Layout handles */
    uint32_t live_table_balanced_models; /* Instantiated Balanced Table handles */
    uint32_t live_table_high_acc_models; /* Instantiated High-Accuracy Table handles */
    uint32_t live_ocr_models;            /* Instantiated OCR slot handles */
    int32_t  ort_intra_op_threads;       /* Concrete active/planned ORT threads (0 if ORT_DEFAULT/invalid) */
    int32_t  opencv_num_threads;         /* Adopted/planned OpenCV policy: -1, 0, or >=1 */
    uint32_t ort_allow_spinning;         /* 0 or 1 */
    uint32_t ort_shared_session;         /* 0 or 1 */
    uint32_t ort_global_threadpool;      /* 0 or 1 */
    uint32_t ort_arena_mode;             /* COrtArenaMode (1..4) when valid, else 0 */
    uint32_t ort_arena_shrink;           /* COrtArenaShrinkMode (1..3) when valid, else 0 */
    uint32_t detected_eff_cpus;          /* floor(raw_eff_cpus) >= 1 */
    uint32_t detected_total_ram_mb;      /* Cgroup/Job capped physical total MiB (clamped UINT32_MAX) */
    uint32_t detected_avail_ram_mb;      /* Conservative lower-bound headroom MiB (may be <64 or 0) */
    uint32_t env_override_mask;          /* CEnvOverrideBit: bits 0..8 (DA) | bits 9, 11..13 (Conversion) */
    uint32_t reserved[6];                /* Zero-filled by SDK */
} CEffectiveRuntimeConfig;

#ifdef __cplusplus
}
#endif

#endif /* COMPDF_CONVERSION_SDK_BASICTYPES_C_H */
