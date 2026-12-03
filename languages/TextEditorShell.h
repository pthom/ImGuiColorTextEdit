//	TextEditor - A syntax highlighting text editor for Dear ImGui.
//	Copyright (c) 2024-2026 Johan A. Goossens. All rights reserved.
//
//	This work is licensed under the terms of the MIT license.
//	For a copy, see <https://opensource.org/licenses/MIT>.


#pragma once


//
//	Include files
//

#include "TextEditorC.h"


//
//	TextEditorShell
//

//	Contributed by Pascal Thomet (https://github.com/pthom)

struct TextEditorShell {
	static bool isNameStart(ImWchar c) {
		return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
	}

	static bool isNameChar(ImWchar c) {
		return isNameStart(c) || (c >= '0' && c <= '9');
	}

	static bool isSpecialParameter(ImWchar c) {
		// $0-$9, $@, $*, $#, $?, $$, $!, $-
		return (c >= '0' && c <= '9') || c == '@' || c == '*' || c == '#' || c == '?' || c == '$' || c == '!' || c == '-';
	}

	static TextEditor::Iterator tokenize(TextEditor::Iterator start, TextEditor::Iterator end, TextEditor::Color& color) {
		auto i = start;

		if (*i++ != '$' || i >= end) {
			return start;
		}

		if (*i == '{') {
			// parameter expansion (${name}, ${#name}, ${name:-default})
			while (i < end && *i != '}') {
				i++;
			}

			color = TextEditor::Color::preprocessor;
			return i < end ? ++i : i;

		} else if (isNameStart(*i)) {
			// variable ($name)
			while (i < end && isNameChar(*i)) {
				i++;
			}

			color = TextEditor::Color::preprocessor;
			return i;

		} else if (isSpecialParameter(*i)) {
			// positional or special parameter ($1, $@, $#)
			color = TextEditor::Color::preprocessor;
			return ++i;
		}

		// command substitution, arithmetic expansion and ANSI-C quoting ($(, $((, $') are left to the other rules
		return start;
	}

	static const TextEditor::Language* getDefinition() {
		static bool initialized = false;
		static TextEditor::Language language;

		if (!initialized) {
			language.name = "Shell";
			language.singleLineComment = "#";
			language.hasSingleQuotedStrings = true;
			language.hasDoubleQuotedStrings = true;
			language.stringEscape = '\\';

			static const char* const keywords[] = {
				"break", "case", "continue", "do", "done", "elif", "else", "esac", "exit", "fi", "for", "if", "in",
				"return", "select", "then", "time", "until", "while"
			};

			static const char* const declarations[] = {
				"alias", "declare", "export", "function", "local", "readonly", "typeset"
			};

			for (auto& keyword : keywords) { language.keywords.insert(keyword); }
			for (auto& declaration : declarations) { language.declarations.insert(declaration); }

			language.isPunctuation = TextEditorC::isPunctuation;
			language.getIdentifier = TextEditorC::getIdentifier;
			language.getNumber = TextEditorC::getNumber;
			language.customTokenizer = tokenize;
			initialized = true;
		}

		return &language;
	}
};
