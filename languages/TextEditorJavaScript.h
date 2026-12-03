//	TextEditor - A syntax highlighting text editor for Dear ImGui.
//	Copyright (c) 2024-2026 Johan A. Goossens. All rights reserved.
//
//	This work is licensed under the terms of the MIT license.
//	For a copy, see <https://opensource.org/licenses/MIT>.


#pragma once


//
//	Include files
//

#include "TextEditorPython.h"


//
//	TextEditorJavaScript
//

//	Contributed by Pascal Thomet (https://github.com/pthom)

struct TextEditorJavaScript {
	static bool isIdentifierChar(ImWchar c) {
		// JavaScript identifiers may contain dollar signs (e.g. $element)
		return TextEditor::CodePoint::isXidContinue(c) || c == '$';
	}

	static TextEditor::Iterator getIdentifier(TextEditor::Iterator start, TextEditor::Iterator end) {
		TextEditor::Iterator i = start;

		if (i < end && (TextEditor::CodePoint::isXidStart(*i) || *i == '$')) {
			i++;

			while (i < end && isIdentifierChar(*i)) {
				i++;
			}
		}

		return i;
	}

	static TextEditor::Iterator getNumber(TextEditor::Iterator start, TextEditor::Iterator end) {
		// same as Python (0x, 0o and 0b prefixes, underscore separators, exponents) plus the BigInt suffix (123n)
		TextEditor::Iterator i = TextEditorPython::getNumber(start, end);

		if (i != start && i < end && *i == 'n') {
			i++;
		}

		return i;
	}

	static const TextEditor::Language* getDefinition() {
		static bool initialized = false;
		static TextEditor::Language language;

		if (!initialized) {
			language.name = "JavaScript";
			language.singleLineComment = "//";
			language.commentStart = "/*";
			language.commentEnd = "*/";
			language.hasSingleQuotedStrings = true;
			language.hasDoubleQuotedStrings = true;
			language.otherStringStart = "`";
			language.otherStringEnd = "`";
			language.stringEscape = '\\';

			static const char* const keywords[] = {
				"async", "await", "break", "case", "catch", "continue", "debugger", "default", "delete", "do", "else",
				"export", "extends", "false", "finally", "for", "from", "if", "import", "in", "instanceof", "new",
				"null", "of", "return", "super", "switch", "this", "throw", "true", "try", "typeof", "undefined",
				"void", "while", "with", "yield"
			};

			static const char* const declarations[] = {
				"class", "const", "function", "let", "static", "var"
			};

			for (auto& keyword : keywords) { language.keywords.insert(keyword); }
			for (auto& declaration : declarations) { language.declarations.insert(declaration); }

			language.isWord = isIdentifierChar;
			language.isPunctuation = TextEditorC::isPunctuation;
			language.getIdentifier = getIdentifier;
			language.getNumber = getNumber;
			language.getQualifiedSeparator = TextEditorPython::getQualifiedSeparator;
			initialized = true;
		}

		return &language;
	}
};
