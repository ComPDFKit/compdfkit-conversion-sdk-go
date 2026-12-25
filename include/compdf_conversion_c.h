#ifndef COMPDF_CONVERSION_SDK_CONVERSION_C_H
#define COMPDF_CONVERSION_SDK_CONVERSION_C_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <wchar.h>

#include "compdf_basictypes_c.h"

#ifdef __cplusplus
extern "C" {
#endif

#define CPDF_WORD_TO_PDF_DIAGNOSTICS_SIZE 8192
#define CPDF_PPT_TO_PDF_DIAGNOSTICS_SIZE 8192
#define CPDF_EXCEL_TO_PDF_DIAGNOSTICS_SIZE 8192

/// \brief Starts the conversion of a PDF file to a Word document.
///
/// \param[in] file_path Path to the input PDF file.
/// \param[in] password Password for opening the PDF file (if required).
/// \param[in] output_path Path where the converted Word document will be saved.
/// \param[in] options \link CConvertOption \endlink settings for conversion.
/// \param[in] callback Optional \link CConvertCallback \endlink function for handling convert operations.
/// \return \link CSDKErrorCode \endlink indicating the success or failure of the operation.
COMPDFKIT_DECL
CSDKErrorCode CSDK_COMPDFKIT_CALL CPDF_StartPDFToWord(COMPDFKIT_STRING file_path, COMPDFKIT_STRING password, COMPDFKIT_STRING output_path, CConvertOption options, CConvertCallback* callback);

/// \brief Starts the conversion of a Word document to a PDF file.
///
/// \param[in] file_path Path to the input Word document.
/// \param[in] output_path Path where the converted PDF file will be saved.
/// \param[in] options \link CConvertOption \endlink settings for conversion; start from CPDF_CONVERT_OPTION_DEFAULT. Word to PDF uses page_ranges and word_pdf_bookmark_mode; the other fields do not apply.
/// \param[in] callback Optional \link CConvertCallback \endlink function for handling convert operations.
/// \param[out] diagnostics Optional caller-owned buffer of CPDF_WORD_TO_PDF_DIAGNOSTICS_SIZE bytes. The buffer receives UTF-8 diagnostics and is not allocated or freed by the SDK. Pass NULL if diagnostics are not needed.
/// \return \link CSDKErrorCode \endlink indicating the success or failure of the operation.
/// e_CErrUnsupportedFeature if the document uses features that may affect fidelity; the PDF is usually still produced,
/// and the first diagnostics line is "output=produced" or "output=not_produced".
/// e_CErrOutOfMemory if the diagnostics buffer cannot hold the complete diagnostics.
COMPDFKIT_DECL
CSDKErrorCode CSDK_COMPDFKIT_CALL CPDF_StartWordToPDF(COMPDFKIT_STRING file_path, COMPDFKIT_STRING output_path, CConvertOption options, CConvertCallback* callback, char* diagnostics);

/// \brief Starts the conversion of a PowerPoint presentation to a PDF file.
///
/// \param[in] file_path Path to the input PowerPoint presentation (.pptx).
/// \param[in] output_path Path where the converted PDF file will be saved.
/// \param[in] options \link CConvertOption \endlink settings for conversion; start from CPDF_CONVERT_OPTION_DEFAULT.
///            PPT to PDF uses page_ranges (1-based original slide numbers; out-of-range numbers are skipped so
///            only valid slides are exported) and ppt_pdf_include_hidden_slides (defaults to false, skipping
///            hidden slides while preserving original slide numbers). All other fields do not apply.
/// \param[in] callback Optional \link CConvertCallback \endlink for progress and cancellation. Caller-owned handle is preserved.
/// \param[out] diagnostics Optional caller-owned buffer of CPDF_PPT_TO_PDF_DIAGNOSTICS_SIZE bytes. The buffer receives
///             UTF-8 diagnostics and is not allocated or freed by the SDK. Pass NULL if diagnostics are not needed.
/// \return \link CSDKErrorCode \endlink indicating the success or failure of the operation.
///         e_CErrUnsupportedFeature if content could not be drawn (the PDF is usually still produced; check the first line
///         "output=produced" vs "output=not_produced").
///         e_CErrOutOfMemory if the diagnostics buffer cannot hold the complete diagnostics.
///         e_CErrFile if the input file does not exist or cannot be opened for reading.
///         e_CErrPDFPassword if the input presentation is encrypted or password-protected.
///         e_CErrPDFFormat if the input is an unsupported format (e.g. legacy .ppt) or corrupted.
///         e_CErrPDFPage if page_ranges selects no valid exportable slide.
///         e_CErrLicensePermissionDeny if the license does not grant PPT to PDF permission.
COMPDFKIT_DECL
CSDKErrorCode CSDK_COMPDFKIT_CALL CPDF_StartPptToPDF(COMPDFKIT_STRING file_path, COMPDFKIT_STRING output_path, CConvertOption options, CConvertCallback* callback, char* diagnostics);

/// \brief Starts the conversion of an Excel workbook (.xlsx/.xlsm) to a PDF file.
///
/// \param[in] file_path Path to the input Excel workbook.
/// \param[in] output_path Path where the converted PDF file will be saved.
/// \param[in] options \link CConvertOption \endlink settings for conversion; start from CPDF_CONVERT_OPTION_DEFAULT. Excel to PDF uses page_ranges and the excel_pdf_* fields; the other fields do not apply.
/// \param[in] callback Optional \link CConvertCallback \endlink function for handling convert operations.
/// \param[out] diagnostics Optional caller-owned buffer of CPDF_EXCEL_TO_PDF_DIAGNOSTICS_SIZE bytes. The buffer receives UTF-8 diagnostics and is not allocated or freed by the SDK. Pass NULL if diagnostics are not needed.
/// \return \link CSDKErrorCode \endlink indicating the success or failure of the operation.
COMPDFKIT_DECL
CSDKErrorCode CSDK_COMPDFKIT_CALL CPDF_StartExcelToPDF(COMPDFKIT_STRING file_path, COMPDFKIT_STRING output_path, CConvertOption options, CConvertCallback* callback, char* diagnostics);

/// \brief Starts the conversion of a PDF file to an RTF document.
///
/// \param[in] file_path Path to the input PDF file.
/// \param[in] password Password for opening the PDF file (if required).
/// \param[in] output_path Path where the converted RTF document will be saved.
/// \param[in] options \link CConvertOption \endlink settings for conversion.
/// \param[in] callback Optional \link CConvertCallback \endlink function for handling convert operations.
/// \return \link CSDKErrorCode \endlink indicating the success or failure of the operation.
COMPDFKIT_DECL
CSDKErrorCode CSDK_COMPDFKIT_CALL CPDF_StartPDFToRtf(COMPDFKIT_STRING file_path, COMPDFKIT_STRING password, COMPDFKIT_STRING output_path, CConvertOption options, CConvertCallback* callback);

/// \brief Starts the conversion of a PDF file to an Excel document.
///
/// \param[in] file_path Path to the input PDF file.
/// \param[in] password Password for opening the PDF file (if required).
/// \param[in] output_path Path where the converted Excel document will be saved.
/// \param[in] options \link CConvertOption \endlink settings for conversion.
/// \param[in] callback Optional \link CConvertCallback \endlink function for handling convert operations.
/// \return \link CSDKErrorCode \endlink indicating the success or failure of the operation.
COMPDFKIT_DECL
CSDKErrorCode CSDK_COMPDFKIT_CALL CPDF_StartPDFToExcel(COMPDFKIT_STRING file_path, COMPDFKIT_STRING password, COMPDFKIT_STRING output_path, CConvertOption options, CConvertCallback* callback);

/// \brief Starts the conversion of a PDF file to a PowerPoint presentation.
///
/// \param[in] file_path Path to the input PDF file.
/// \param[in] password Password for opening the PDF file (if required).
/// \param[in] output_path Path where the converted PowerPoint presentation will be saved.
/// \param[in] options \link CConvertOption \endlink settings for conversion.
/// \param[in] callback Optional \link CConvertCallback \endlink function for handling convert operations.
/// \return \link CSDKErrorCode \endlink indicating the success or failure of the operation.
COMPDFKIT_DECL
CSDKErrorCode CSDK_COMPDFKIT_CALL CPDF_StartPDFToPpt(COMPDFKIT_STRING file_path, COMPDFKIT_STRING password, COMPDFKIT_STRING output_path, CConvertOption options, CConvertCallback* callback);

/// \brief Starts the conversion of a PDF file to an HTML document.
///
/// \param[in] file_path Path to the input PDF file.
/// \param[in] password Password for opening the PDF file (if required).
/// \param[in] output_path Path where the converted HTML document will be saved.
/// \param[in] options \link CConvertOption \endlink settings for conversion.
/// \param[in] callback Optional \link CConvertCallback \endlink function for handling convert operations.
/// \return \link CSDKErrorCode \endlink indicating the success or failure of the operation.
COMPDFKIT_DECL
CSDKErrorCode CSDK_COMPDFKIT_CALL CPDF_StartPDFToHtml(COMPDFKIT_STRING file_path, COMPDFKIT_STRING password, COMPDFKIT_STRING output_path, CConvertOption options, CConvertCallback* callback);

/// \brief Starts the conversion of a PDF file to an image format.
///
/// \param[in] file_path Path to the input PDF file.
/// \param[in] password Password for opening the PDF file (if required).
/// \param[in] output_path Path where the converted images will be saved.
/// \param[in] options \link CConvertOption \endlink settings for conversion.
/// \param[in] callback Optional \link CConvertCallback \endlink function for handling convert operations.
/// \return \link CSDKErrorCode \endlink indicating the success or failure of the operation.
COMPDFKIT_DECL
CSDKErrorCode CSDK_COMPDFKIT_CALL CPDF_StartPDFToImage(COMPDFKIT_STRING file_path, COMPDFKIT_STRING password, COMPDFKIT_STRING output_path, CConvertOption options, CConvertCallback* callback);

/// \brief Starts the conversion of a PDF file to a searchable PDF.
///
/// \param[in] file_path Path to the input PDF file.
/// \param[in] password Password for opening the PDF file (if required).
/// \param[in] output_path Path where the searchable PDF will be saved.
/// \param[in] options \link CConvertOption \endlink settings for conversion.
/// \param[in] callback Optional \link CConvertCallback \endlink function for handling convert operations.
/// \return \link CSDKErrorCode \endlink indicating the success or failure of the operation.
COMPDFKIT_DECL
CSDKErrorCode CSDK_COMPDFKIT_CALL CPDF_StartPDFToSearchablePDF(COMPDFKIT_STRING file_path, COMPDFKIT_STRING password, COMPDFKIT_STRING output_path, CConvertOption options, CConvertCallback* callback);

/// \brief Starts the conversion of a PDF file to a plain text file.
///
/// \param[in] file_path Path to the input PDF file.
/// \param[in] password Password for opening the PDF file (if required).
/// \param[in] output_path Path where the converted text file will be saved.
/// \param[in] options \link CConvertOption \endlink settings for conversion.
/// \param[in] callback Optional \link CConvertCallback \endlink function for handling convert operations.
/// \return \link CSDKErrorCode \endlink indicating the success or failure of the operation.
COMPDFKIT_DECL
CSDKErrorCode CSDK_COMPDFKIT_CALL CPDF_StartPDFToTxt(COMPDFKIT_STRING file_path, COMPDFKIT_STRING password, COMPDFKIT_STRING output_path, CConvertOption options, CConvertCallback* callback);

/// \brief Starts the conversion of a PDF file to a JSON file.
///
/// \param[in] file_path Path to the input PDF file.
/// \param[in] password Password for opening the PDF file (if required).
/// \param[in] output_path Path where the converted JSON file will be saved.
/// \param[in] options \link CConvertOption \endlink settings for conversion.
/// \param[in] callback Optional \link CConvertCallback \endlink function for handling convert operations.
/// \return \link CSDKErrorCode \endlink indicating the success or failure of the operation.
COMPDFKIT_DECL
CSDKErrorCode CSDK_COMPDFKIT_CALL CPDF_StartPDFToJson(COMPDFKIT_STRING file_path, COMPDFKIT_STRING password, COMPDFKIT_STRING output_path, CConvertOption options, CConvertCallback* callback);

/// \brief Starts the conversion of a PDF file to a Markdown file.
///
/// \param[in] file_path Path to the input PDF file.
/// \param[in] password Password for opening the PDF file (if required).
/// \param[in] output_path Path where the converted Markdown file will be saved.
/// \param[in] options \link CConvertOption \endlink settings for conversion.
/// \param[in] callback Optional \link CConvertCallback \endlink function for handling convert operations.
/// \return \link CSDKErrorCode \endlink indicating the success or failure of the operation.
COMPDFKIT_DECL
CSDKErrorCode CSDK_COMPDFKIT_CALL CPDF_StartPDFToMarkdown(COMPDFKIT_STRING file_path, COMPDFKIT_STRING password, COMPDFKIT_STRING output_path, CConvertOption options, CConvertCallback* callback);

/// \brief Starts the conversion of a PDF file to an OFD document.
///
/// \param[in] file_path Path to the input PDF file.
/// \param[in] password Password for opening the PDF file (if required).
/// \param[in] output_path Path where the converted OFD document will be saved.
/// \param[in] options \link CConvertOption \endlink settings for conversion.
/// \param[in] callback Optional \link CConvertCallback \endlink function for handling convert operations.
/// \return \link CSDKErrorCode \endlink indicating the success or failure of the operation.
COMPDFKIT_DECL
CSDKErrorCode CSDK_COMPDFKIT_CALL CPDF_StartPDFToOfd(COMPDFKIT_STRING file_path, COMPDFKIT_STRING password, COMPDFKIT_STRING output_path, CConvertOption options, CConvertCallback* callback);

#ifdef __cplusplus
}

#endif

#endif /* COMPDF_CONVERSION_SDK_CONVERSION_C_H */
