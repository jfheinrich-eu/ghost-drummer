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
  ['adjacent trailers', breaking + '\n\n' + change + '\n' + signed],
  ['separate paragraphs', breaking + '\n\n' + change + '\n\n' + signed],
  ['additional trailer', normal + '\n\nRefs: #1\n' + signed]
]) test('accept ' + name, () => assert.equal(validate(message), null))

for (const [name, message] of [
  ['missing signature', normal],
  ['empty name', normal + '\n\nSigned-off-by:   <user@example.org>'],
  ['duplicate signature', normal + '\n\n' + signed + '\n' + signed],
  ['separate duplicates', normal + '\n\n' + signed + '\n\n' + signed],
  ['invalid address', normal + '\n\nSigned-off-by: Example <a@b@c>'],
  ['body signature', normal + '\n\n' + signed + '\nmore text'],
  ['bad subject', 'Add plan\n\n' + signed],
  ['trailing period', normal + '.\n\n' + signed],
  ['missing separator', normal + '\n' + signed],
  ['missing marker', normal + '\n\n' + change + '\n\n' + signed],
  ['missing footer', breaking + '\n\n' + signed]
]) test('reject ' + name, () => assert.ok(validate(message)))
