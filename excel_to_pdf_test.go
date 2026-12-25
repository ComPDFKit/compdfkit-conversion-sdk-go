package compdf

import (
	"os"
	"testing"
)

func TestExcelPdfEnumValues(t *testing.T) {
	if ExcelPdfPublishEntireWorkbook != 0 || ExcelPdfPublishActiveSheet != 1 || ExcelPdfPublishSpecificSheets != 2 {
		t.Fatalf("unexpected ExcelPdfPublishScope values")
	}
	if ExcelPdfBookmarkNone != 0 || ExcelPdfBookmarkSheets != 1 {
		t.Fatalf("unexpected ExcelPdfBookmarkMode values")
	}
	if ExcelPdfFitFollowFile != 0 || ExcelPdfFitAllRowsOnOnePage != 4 {
		t.Fatalf("unexpected ExcelPdfFitMode values")
	}
	if ExcelPdfPaperSizeFollowFile != 0 || ExcelPdfPaperSizeA4 != 9 || ExcelPdfPaperSizeB5 != 13 {
		t.Fatalf("unexpected ExcelPdfPaperSize values")
	}
	if ExcelPdfOrientationFollowFile != 0 || ExcelPdfOrientationPortrait != 1 || ExcelPdfOrientationLandscape != 2 {
		t.Fatalf("unexpected ExcelPdfOrientation values")
	}
	if ExcelPdfPrintFollowFile != 0 || ExcelPdfPrintOn != 1 || ExcelPdfPrintOff != 2 {
		t.Fatalf("unexpected ExcelPdfPrintOption values")
	}
	if ExcelPdfCommentFollowFile != 0 || ExcelPdfCommentNone != 1 || ExcelPdfCommentAtEnd != 2 || ExcelPdfCommentAsDisplayed != 3 {
		t.Fatalf("unexpected ExcelPdfCommentMode values")
	}
}

func TestNewExcelOptionsDefaultsAndToConvert(t *testing.T) {
	opts := NewExcelOptions()
	if opts.ExcelPdfPublishScope != ExcelPdfPublishEntireWorkbook {
		t.Fatalf("unexpected default publish scope: %v", opts.ExcelPdfPublishScope)
	}
	if len(opts.ExcelPdfSheetNames) != 0 {
		t.Fatalf("expected empty sheet names, got %v", opts.ExcelPdfSheetNames)
	}
	if opts.ExcelPdfIgnorePrintAreas {
		t.Fatalf("expected ExcelPdfIgnorePrintAreas false by default")
	}
	if !opts.ExcelPdfIncludeDocumentProperties {
		t.Fatalf("expected ExcelPdfIncludeDocumentProperties true by default")
	}
	if opts.ExcelPdfBookmarkMode != ExcelPdfBookmarkNone ||
		opts.ExcelPdfFitMode != ExcelPdfFitFollowFile ||
		opts.ExcelPdfPaperSize != ExcelPdfPaperSizeFollowFile ||
		opts.ExcelPdfOrientation != ExcelPdfOrientationFollowFile ||
		opts.ExcelPdfPrintGridlines != ExcelPdfPrintFollowFile ||
		opts.ExcelPdfPrintHeadings != ExcelPdfPrintFollowFile ||
		opts.ExcelPdfCommentMode != ExcelPdfCommentFollowFile {
		t.Fatalf("unexpected default excel_pdf_* enum fields")
	}

	opts.ExcelPdfPublishScope = ExcelPdfPublishSpecificSheets
	opts.ExcelPdfSheetNames = []string{"Sheet1", "Sheet2"}
	opts.ExcelPdfIgnorePrintAreas = true
	opts.ExcelPdfIncludeDocumentProperties = false
	opts.ExcelPdfBookmarkMode = ExcelPdfBookmarkSheets
	opts.ExcelPdfFitMode = ExcelPdfFitSheetOnOnePage
	opts.ExcelPdfPaperSize = ExcelPdfPaperSizeA4
	opts.ExcelPdfOrientation = ExcelPdfOrientationLandscape
	opts.ExcelPdfPrintGridlines = ExcelPdfPrintOn
	opts.ExcelPdfPrintHeadings = ExcelPdfPrintOff
	opts.ExcelPdfCommentMode = ExcelPdfCommentAtEnd

	conv := opts.toConvert()
	if conv.ExcelPdfPublishScope != ExcelPdfPublishSpecificSheets ||
		len(conv.ExcelPdfSheetNames) != 2 ||
		!conv.ExcelPdfIgnorePrintAreas ||
		conv.ExcelPdfIncludeDocumentProperties ||
		conv.ExcelPdfBookmarkMode != ExcelPdfBookmarkSheets ||
		conv.ExcelPdfFitMode != ExcelPdfFitSheetOnOnePage ||
		conv.ExcelPdfPaperSize != ExcelPdfPaperSizeA4 ||
		conv.ExcelPdfOrientation != ExcelPdfOrientationLandscape ||
		conv.ExcelPdfPrintGridlines != ExcelPdfPrintOn ||
		conv.ExcelPdfPrintHeadings != ExcelPdfPrintOff ||
		conv.ExcelPdfCommentMode != ExcelPdfCommentAtEnd {
		t.Fatalf("toConvert did not preserve excel_pdf_* fields")
	}
}

func TestStartExcelToPDFDisabledOrLicensed(t *testing.T) {
	if os.Getenv("COMPDFKIT_LICENSE") == "" {
		t.Skip("COMPDFKIT_LICENSE not set; skipping native ExcelToPDF call")
	}
}
