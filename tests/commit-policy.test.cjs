'use strict'

const test = require('node:test')
const assert = require('node:assert/strict')
const validate = require('../.github/scripts/commit-policy.cjs')
const signed = 'Signed-off-by: Example User <user@example.org>'
const normal = 'docs: Add plan'
const breaking = 'feat(api)!: Replace mapping'
const change = 'BREAKING CHANGE: Replace the old mapping'

for (const [name, message] of [
  ['standard', normal + '\n\n' + signed],
  ['CRLF', normal + '\r\n\r\n' + signed + '\r\n'],
  ['body example', normal + '\n\nExample:\n' + change + '\n\n' + signed],
  ['body with introductory text', normal + '\n\nExample: trailer syntax\n' + change + '\n\n' + signed],
  ['adjacent trailers', breaking + '\n\n' + change + '\n' + signed],
  ['wrapped breaking change', breaking + '\n\n' + change + '\n  with a new layout.\n' + signed],
  ['wrapped value before separate sign-off', breaking + '\n\n' + change + '\nMore detail.\n\n' + signed],
  ['hash reference', normal + '\n\nRefs #1\n' + signed],
  ['mixed trailers', breaking + '\n\nRefs #42\n' + change + '\nMore detail.\n' + signed],
  ['wrapped reference after sign-off', normal + '\n\n' + signed + '\nRefs #1\nand #2'],
  ['separate paragraphs', breaking + '\n\n' + change + '\n\n' + signed],
  ['referenced change before separate sign-off', breaking + '\n\nRefs #1\n' + change + '\n\n' + signed],
  ['multi-paragraph change', breaking + '\n\n' + change + '\n\nMore detail.\n\n' + signed],
  ['combined change and references', breaking + '\n\nBody.\n\nRefs: #1\n' + change +
    '\n\nMore detail.\n\nRefs #2\n' + signed],
  ['additional trailer', normal + '\n\nRefs: #1\n' + signed]
]) test('accept ' + name, () => assert.equal(validate(message), null))

for (const [name, message] of [
  ['missing signature', normal],
  ['empty name', normal + '\n\nSigned-off-by:   <user@example.org>'],
  ['duplicate signature', normal + '\n\n' + signed + '\n' + signed],
  ['invalid hash signature', normal + '\n\n' + signed + '\nSigned-off-by #2'],
  ['separate duplicates', normal + '\n\n' + signed + '\n\n' + signed],
  ['invalid address', normal + '\n\nSigned-off-by: Example <a@b@c>'],
  ['body signature', normal + '\n\n' + signed + '\nmore text'],
  ['text before sign-off', normal + '\n\nnot a footer\n' + signed],
  ['multiline sign-off', normal + '\n\n' + signed + '\n  extra text\nRefs #1'],
  ['missing marker with reference', normal + '\n\nRefs #1\n' + change + '\n' + signed],
  ['body example as only breaking note', breaking + '\n\nExample:\n' + change + '\n\n' + signed],
  ['bad subject', 'Add plan\n\n' + signed],
  ['trailing period', normal + '.\n\n' + signed],
  ['missing separator', normal + '\n' + signed],
  ['missing marker', normal + '\n\n' + change + '\n\n' + signed],
  ['missing marker before separate signature', normal + '\n\nRefs #1\n' + change + '\n\n' + signed],
  ['missing marker across paragraphs', normal + '\n\n' + change + '\n\nMore detail.\n\n' + signed],
  ['introductory text as footer', breaking + '\n\nExample: trailer syntax\n' + change + '\n\n' + signed],
  ['missing footer', breaking + '\n\n' + signed]
]) test('reject ' + name, () => assert.ok(validate(message)))
